import time
import threading

import cv2
from flask import Flask, Response
from gpiozero import OutputDevice
from picamera2 import Picamera2
from libcamera import Transform
from ultralytics import YOLO

from target_selection import select_target
from tracking_io import gpio_levels_for_tracking


LEFT_GPIO = 17
RIGHT_GPIO = 27
FORWARD_GPIO = 22

app = Flask(__name__)
camera = None
model = None
left_output = None
right_output = None
target_id = None
latest_frame = None
frame_sequence = 0
frame_condition = threading.Condition()
stop_event = threading.Event()


@app.route("/")
def index():
    return """
    <!doctype html>
    <html>
      <head><title>Person tracking</title></head>
      <body style="background:#111;color:#eee;text-align:center;font-family:sans-serif">
        <h2>YOLO person tracking</h2>
        <img src="/video_feed" style="max-width:100%;height:auto">
        <p>Left: BCM GPIO17 | Right: BCM GPIO27 | Forward: BCM GPIO22</p>
      </body>
    </html>
    """


def generate_frames():
    sequence = -1
    while not stop_event.is_set():
        with frame_condition:
            frame_condition.wait_for(
                lambda: frame_sequence != sequence or stop_event.is_set(),
                timeout=1,
            )
            if stop_event.is_set():
                break
            sequence = frame_sequence
            frame = latest_frame

        if frame is not None:
            yield (
                b"--frame\r\n"
                b"Content-Type: image/jpeg\r\n\r\n"
                + frame
                + b"\r\n"
            )


@app.route("/video_feed")
def video_feed():
    return Response(
        generate_frames(),
        mimetype="multipart/x-mixed-replace; boundary=frame",
    )


def tracking_loop():
    global target_id, latest_frame, frame_sequence

    last_reported_state = None
    try:
        while not stop_event.is_set():
            frame = camera.capture_array()
            result = model.track(
                source=frame,
                persist=True,
                tracker="bytetrack.yaml",
                classes=[0],
                imgsz=320,
                conf=0.25,
                device="cpu",
                verbose=False,
            )[0]
            boxes = result.boxes

            track_ids = (
                boxes.id.int().cpu().tolist()
                if boxes.id is not None
                else None
            )
            confidences = boxes.conf.cpu().tolist() if len(boxes) > 0 else []
            target_index, next_target_id = select_target(
                track_ids, confidences, target_id
            )

            if next_target_id != target_id and next_target_id is not None:
                print(f"Selected target ID: {next_target_id}")
            target_id = next_target_id

            direction = "NO PERSON"
            annotated = result.plot()
            if target_index is not None:
                box = boxes[target_index]
                x1, y1, x2, y2 = box.xyxy[0].tolist()
                center_x = (x1 + x2) / 2
                frame_width = frame.shape[1]

                if center_x < frame_width / 3:
                    direction = "LEFT"
                elif center_x > 2 * frame_width / 3:
                    direction = "RIGHT"
                else:
                    direction = "CENTER"

                cv2.rectangle(
                    annotated,
                    (int(x1), int(y1)),
                    (int(x2), int(y2)),
                    (0, 255, 0),
                    2,
                )

            left_active, right_active, forward_active = (
                gpio_levels_for_tracking(
                    direction, person_detected=target_index is not None
                )
            )
            if left_active:
                right_output.off()
                left_output.on()
            elif right_active:
                left_output.off()
                right_output.on()
            else:
                left_output.off()
                right_output.off()
            if forward_active:
                forward_output.on()
            else:
                forward_output.off()

            state = (
                target_id,
                direction,
                left_active,
                right_active,
                forward_active,
            )
            if state != last_reported_state:
                print(
                    f"Target ID: {target_id}, Direction: {direction}, "
                    f"GPIO{LEFT_GPIO}={int(left_active)}, "
                    f"GPIO{RIGHT_GPIO}={int(right_active)}, "
                    f"GPIO{FORWARD_GPIO}={int(forward_active)}"
                )
                last_reported_state = state

            cv2.putText(
                annotated,
                f"Target: {target_id} | Direction: {direction} | "
                f"Forward: {'ON' if forward_active else 'OFF'}",
                (12, 28),
                cv2.FONT_HERSHEY_SIMPLEX,
                0.65,
                (0, 255, 0),
                2,
            )
            success, buffer = cv2.imencode(".jpg", annotated)
            if success:
                with frame_condition:
                    latest_frame = buffer.tobytes()
                    frame_sequence += 1
                    frame_condition.notify_all()
    finally:
        left_output.off()
        right_output.off()
        forward_output.off()
        stop_event.set()
        with frame_condition:
            frame_condition.notify_all()


def main():
    global camera, model, left_output, right_output, forward_output

    camera_started = False
    tracker_thread = None
    forward_output = None

    try:
        stop_event.clear()
        left_output = OutputDevice(LEFT_GPIO, initial_value=False)
        right_output = OutputDevice(RIGHT_GPIO, initial_value=False)
        forward_output = OutputDevice(FORWARD_GPIO, initial_value=False)

        model = YOLO("yolo11n.pt")

        camera = Picamera2()
        camera.configure(
            camera.create_video_configuration(
                main={"size": (640, 480), "format": "RGB888"},
                transform=Transform(vflip=True,hflip=True)
            )
        )
        camera.start()
        camera_started = True
        time.sleep(2)

        tracker_thread = threading.Thread(
            target=tracking_loop,
            name="yolo-tracker",
            daemon=True,
        )
        tracker_thread.start()

        print(
            f"YOLO tracking active independently of the browser. "
            f"Open http://127.0.0.1:8000/ for live video. "
            f"Left=BCM{LEFT_GPIO}, right=BCM{RIGHT_GPIO}, "
            f"forward=BCM{FORWARD_GPIO}. "
            "(Ctrl+C to stop)"
        )
        app.run(host="127.0.0.1", port=8000, debug=False, threaded=True)

    except KeyboardInterrupt:
        print("\nStopping tracking.")
    finally:
        stop_event.set()
        with frame_condition:
            frame_condition.notify_all()
        if tracker_thread is not None:
            tracker_thread.join()
        if left_output is not None:
            left_output.off()
            left_output.close()
        if right_output is not None:
            right_output.off()
            right_output.close()
        if forward_output is not None:
            forward_output.off()
            forward_output.close()
        if camera is not None:
            if camera_started:
                camera.stop()
            camera.close()


if __name__ == "__main__":
    main()
