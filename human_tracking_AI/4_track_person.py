
import time
import cv2

from flask import Flask, Response
from picamera2 import Picamera2
from ultralytics import YOLO

app = Flask(__name__)

# 1. Load YOLO model
model = YOLO("yolo11n.pt")

# 2. Initialize Camera
camera = Picamera2()
config = camera.create_video_configuration(
    main={"size": (640, 480), "format": "RGB888"}
)
camera.configure(config)
camera.start()
time.sleep(2)

# Person selected for following
target_id = None


def generate_frames():
    global target_id

    while True:
        # 3. Capture a frame
        frame = camera.capture_array()

        # 4. YOLO + ByteTrack
        results = model.track( #track the frame using YOLO and ByteTrack
            source=frame,
            persist=True,
            tracker="bytetrack.yaml",
            classes=[0],
            imgsz=320,
            conf=0.25,
            device="cpu",
            verbose=False
        )

        result = results[0]
        boxes = result.boxes
        annotated = result.plot()

        direction = "SEARCHING"
        target_found = False

        # 5. Get tracking IDs
        if boxes.id is not None and len(boxes) > 0:
            ids = boxes.id.int().cpu().tolist()
            confidences = boxes.conf.cpu().tolist()

            # Select target only once
            if target_id is None:
                best_index = max(
                    range(len(confidences)),
                    key=lambda i: confidences[i]
                )
                target_id = ids[best_index]
                print(f"Selected target ID: {target_id}")

            # 6. Find selected person
            for i, track_id in enumerate(ids):
                if track_id != target_id:
                    continue

                target_found = True
                box = boxes[i]

                x1, y1, x2, y2 = box.xyxy[0].tolist()
                center_x = (x1 + x2) / 2
                width = frame.shape[1]

                if center_x < width / 3:
                    direction = "LEFT"
                elif center_x > 2 * width / 3:
                    direction = "RIGHT"
                else:
                    direction = "CENTER"

                # Highlight selected target in green
                cv2.rectangle(
                    annotated,
                    (int(x1), int(y1)),
                    (int(x2), int(y2)),
                    (0, 255, 0),
                    3
                )

                print(
                    f"Target ID: {target_id}, "
                    f"Center X: {center_x:.1f}, "
                    f"Direction: {direction}"
                )
                break

        if target_id is not None and not target_found:
            direction = "TARGET LOST - STOP"

        # 7. Display tracking status
        target_text = (
            str(target_id) if target_id is not None else "None"
        )

        cv2.putText(
            annotated,
            f"Target ID: {target_text}",
            (15, 30),
            cv2.FONT_HERSHEY_SIMPLEX,
            0.7,
            (0, 255, 0),
            2
        )

        cv2.putText(
            annotated,
            f"Direction: {direction}",
            (15, 65),
            cv2.FONT_HERSHEY_SIMPLEX,
            0.65,
            (0, 255, 0),
            2
        )
        
        # 8. Stream video to browser
        success, buffer = cv2.imencode(".jpg", annotated)

        if success:
            yield (
                b"--frame\r\n"
                b"Content-Type: image/jpeg\r\n\r\n"
                + buffer.tobytes()
                + b"\r\n"
            )


@app.route("/")
def index():
    return """
    <html>
    <head><title>Milk Frog Human Tracking</title></head>
    <body style="background:#111; color:white;
                 text-align:center; font-family:Arial;">
        <h1>Milk Frog - Human Tracking</h1>
        <img src="/video_feed" width="640"
             style="max-width:100%;">
        <p>YOLO11 Nano + ByteTrack</p>
    </body>
    </html>
    """


@app.route("/video_feed")
def video_feed():
    return Response(
        generate_frames(),
        mimetype="multipart/x-mixed-replace; boundary=frame"
    )


if __name__ == "__main__":
    try:
        app.run(
            host="127.0.0.1",
            port=5001,
            debug=False,
            threaded=False
        )
    finally:
        camera.stop()
        camera.close()
