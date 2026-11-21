
#This script uses the YOLO (You Only Look Once) object detection model to detect people in an image. 
# It loads a pretrained YOLO Nano model, processes a specified image to identify people, 
# and outputs the number of detected individuals along with their confidence scores and bounding box coordinates. 
# The annotated image is then saved for further use.

from ultralytics import YOLO

model = YOLO("yolo11n.pt") #load pretrained YOLO Nano model

#run person detection on the captured photo
results = model.predict( #results is a list of results for each image
    source="/home/pi/test.jpg",
    classes=[0],       #class 0 = person
    imgsz=320, #set image size for detection
    device="cpu",
    conf=0.25 #set confidence threshold for detection
)

#store as torch tensor for further processing
for result in results: #print detection results, result is a single result object for each image
    print("Number of people:", len(result.boxes)) #number of boxes detected in the image
    #result.boxes is a list of bounding boxes detected in the image, each box has attributes like confidence and coordinates
    for box in result.boxes:
        print("Confidence:", float(box.conf[0])) #conf[0] is the confidence score for the detected box, 0  is the index of the tensor
        print("Bounding Box:", box.xyxy[0].tolist()) #xyxy[0] is the coordinates of the bounding box in the format [x1, y1, x2, y2]

    result.save(filename="detected_person.jpg") #save annotated image

print("Detection completed!")
