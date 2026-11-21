# show the live camera feed with YOLO11 Nano person detection on a web page


import time # for sleep
import cv2 # for image processing

from flask import Flask, Response # for web server and streaming
from picamera2 import Picamera2 # for Raspberry Pi camera
from ultralytics import YOLO

app = Flask(__name__) # create Flask app object

model = YOLO("yolo11n.pt") #load YOLO model

camera = Picamera2()
config = camera.create_video_configuration(
    main={"size": (640, 480), "format": "RGB888"}
)
camera.configure(config)
camera.start()
time.sleep(2)

def generate_frames():
    while True:
        # Capture camera frame
        frame = camera.capture_array()

        # Detect people
        results = model.predict(
            source=frame,
            classes=[0],
            imgsz=320,
            conf=0.4,
            device="cpu",
            verbose=False #avoid printing to console
        )

        result = results[0]
        boxes = result.boxes

        # Draw YOLO bounding boxes
        annotated = result.plot() #result has enough data to plot the image, draw all the boxes

        direction = "NO PERSON"  #default direction if no person is detected

        if len(boxes) > 0:
            # Choose highest-confidence person
            best_index = int(boxes.conf.argmax().item())
            box = boxes[best_index]

            x1, y1, x2, y2 = box.xyxy[0].tolist()
            center_x = (x1 + x2) / 2

            image_width = frame.shape[1] #640

            if center_x < image_width / 3:
                direction = "LEFT"
            elif center_x > 2 * image_width / 3:
                direction = "RIGHT"
            else:
                direction = "CENTER"

        # Display information on the video
        cv2.putText( #draw the text, which shows the number of people detected and the direction of the best person
            annotated,
            f"People: {len(boxes)} | {direction}",
            (15, 30), #coordinates for the text
            cv2.FONT_HERSHEY_SIMPLEX, #font
            0.7,
            (0, 255, 0), #color, grenn
            2 #thickness
        )

        # Encode frame as JPEG
        success, buffer = cv2.imencode(".jpg", annotated) #send the annotated frame to jpg mode, success is a boolean indicating if the encoding was successful, 
        #buffer is the encoded image data

        if not success:
            continue

        frame_bytes = buffer.tobytes() #convert the numpy array to bytes, to stream to the browser

        # Send video frame to browser
        yield ( #continually send the frames to the browser, yield is used to return a generator object that can be iterated over
            b"--frame\r\n" #new frame is coming
            b"Content-Type: image/jpeg\r\n\r\n" #jpeg image data is coming
            + frame_bytes #the real data to be plotted
            + b"\r\n" #change line to indicate the end of the frame
        )


@app.route("/") #the website that is end with / wull initiate the index function 
#html represents webpage, head means the title of the webpage, body means the content of the webpage
#h1 means the main heading of the webpage shown on the page 
# img means the image to be displayed on the webpage, which will jump to the video feed, 
# p means the paragraph to be displayed on the webpage
def index(): 
    return """
    <html> 
    <head>
        <title>Milk Frog AI Camera</title>
    </head>
    <body style="background:#111; color:white;
                 text-align:center; font-family:Arial;">
        <h1>Milk Frog - Live Person Detection</h1>
        <img src="/video_feed" width="640"
             style="max-width:100%;">
        <p>Raspberry Pi 5 + YOLO11 Nano</p>
    </body>
    </html>
    """


@app.route("/video_feed")
def video_feed(): #jump to video feed whenn the website is end with /video_feed
    return Response( #generate HTTP response to the browser, which will be a video stream
        generate_frames(), #constantly generate bytes of the video stream, which will be sent to the browser
        mimetype="multipart/x-mixed-replace; boundary=frame" #allow the browser to display the video stream as a series of images, rather than a single image, boundary is the frame
    )


if __name__ == "__main__": #run this function directly, not imported as a module
    try:
        app.run( #The Raspberry Pi starts the Flask server and listens for incoming network requests on its local address `127.0.0.1:5001`.
            host="127.0.0.1", # Only listen on Raspberry Pi localhost
            port=5001, #
            debug=False, #disable debug
            threaded=True # allow multiple threads to handle requests
        )
    finally:
        camera.stop()
        camera.close()
