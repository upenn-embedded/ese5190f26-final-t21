
# This script uses the YOLO (You Only Look Once) object detection model to detect people in real-time using a Raspberry Pi camera.
#detect continuously, not use a single picture

import time
import cv2
from picamera2 import Picamera2
from ultralytics import YOLO

model = YOLO("yolo11n.pt") #load the pretrained YOLO Nano model

camera = Picamera2() #initialize Raspberry Pi Camera 
config = camera.create_video_configuration( #set the camera configuration for video capture
    main={"size": (640, 480), "format": "RGB888"} #RGB888 format with a resolution of 640x480, 640 is the width and 480 is the height
)
camera.configure(config) #apply the configuration to the camera
camera.start() #start the camera

time.sleep(2) #wait for the camera to warm up   

print("Camera started!")
print("Starting real-time person detection...")
print("Press Ctrl+C to stop.")

frame_count = 0 #use a counter to keep track of the number of frames processed

try:
    while True:
        frame = camera.capture_array() #store the captured frame in a variable, capture one frame at a time, store as a numpy array

        results = model.predict(#run YOLO person detection
            source=frame, #use the captured frame as input
            classes=[0],
            imgsz=320,
            conf=0.4,
            device="cpu",
            verbose=False #disable to reduce too much output in the console, set to True for debugging
        )

        result = results[0] #get the first result from the list, have to use 0 because the results is a list even though only one frame per time
        boxes = result.boxes #get the information about the detected bounding boxes, result.boxes is a list of bounding boxes detected in the image, each box has attributes like confidence and coordinates


        print(f"Frame {frame_count}: {len(boxes)} person(s)") #display detection information

        if len(boxes) > 0:
            best_index = int(boxes.conf.argmax().item()) #select the person with highest confidence
            box = boxes[best_index] #pick the best one

            x1, y1, x2, y2 = box.xyxy[0].tolist()
            center_x = (x1 + x2) / 2

            image_width = frame.shape[1] #get the width

            if center_x < image_width / 3:
                direction = "LEFT"
            elif center_x > 2 * image_width / 3:
                direction = "RIGHT"
            else:
                direction = "CENTER"

            print(
                f"  Person center X: {center_x:.1f}, " #one decimal place
                f"Direction: {direction}" #display in terminal
            )

        if frame_count % 20 == 0: #save an annotated frame every 20 frames, update the box every 20 frames
            annotated = result.plot() #draw the bounding boxes on the frame, result.plot() returns an annotated image with bounding boxes drawn on it
            cv2.imwrite("realtime_result.jpg", annotated) #save the annotated frame
            print("  Saved realtime_result.jpg")

        frame_count += 1

except KeyboardInterrupt:
    print("\nStopping detection...")

finally:
    camera.stop() 
    camera.close() #close the camera to free up resources
    print("Camera stopped.")
