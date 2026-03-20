import cv2 
import numpy as np
import math 
import sys
import time 
import serial
from picamera2 import Picamera2

ser = serial.Serial('/dev/serial0', 9600, timeout=1)
time.sleep(2)
picam2 = Picamera2()
picam2.start()

#Ngưỡng màu vàng 
yellow_lower = np.array([10, 0, 100])
yellow_upper = np.array([100, 80, 255])

#Ngưỡng màu đỏ 
red_lower = np.array([120, 200, 130])
red_upper = np.array([170, 255, 255])

#Ngưỡng màu xanh 
blue_lower = np.array([0, 50, 140])
blue_upper = np.array([40, 140, 255])

while True:
    frame = picam2.capture_array()
    frame = cv2.resize(frame, (300, 300))
    hsv = cv2.cvtColor(frame, cv2.COLOR_BGR2HSV)

    #tạo mask cho từng màu đã biết 
    mask_yellow = cv2.inRange(hsv, yellow_lower, yellow_upper)
    mask_red = cv2.inRange(hsv, red_lower, red_upper)
    mask_blue = cv2.inRange(hsv, blue_lower, blue_upper)

    #gộp tất cả mask lại 
    mask_known_colors = cv2.bitwise_or(mask_yellow, mask_red)
    mask_known_colors = cv2.bitwise_or(mask_known_colors, mask_blue)

    #tạo mask cho các màu còn lại(ko thuộc 3 màu trên)
    mask_other = cv2.bitwise_not(mask_known_colors)

    #tính tổng số pixel 
    total_pixels = hsv.shape[0] * hsv.shape[1]
    
    #tính phần trăm cho từng màu 
    percent_yellow = np.count_nonzero(mask_yellow) / total_pixels * 100
    percent_red = np.count_nonzero(mask_red) / total_pixels * 100
    percent_blue = np.count_nonzero(mask_blue) / total_pixels * 100
    percent_other = np.count_nonzero(mask_other) / total_pixels * 100

    #in ra ket quả 
    print(int(percent_yellow), int(percent_red), int(percent_blue), int(percent_other))

    #chuyển sang số nguyên trước khi tạo chuỗi 
    a = str(min(max(int(percent_yellow), 0), 99))
    b = str(min(max(int(percent_red), 0), 99))
    c = str(min(max(int(percent_blue), 0), 99))
    d = str(min(max(int(percent_other), 0), 99))
    #màu còn lại 
    message = f"{a} - {b}_{c} + {d}\n"
    ser.write(message.encode())

    cv2.imshow("Camera", frame)

    if cv2.waitKey(1) == ord("q"):
        break

    cv2.destroyAllWindows()



