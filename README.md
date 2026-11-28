# Desk-Box
So desk box is a small device with an esp32 and a DHT 11 temperature and humidity sensor which will display the temp and humidity inside my room on a TFT Display. This is mainly monitor the humidity when working in my room and see if it is under control and not above certain limits which may hard my laptop and 3d printer.

<img width="764" height="514" alt="Screenshot 2026-11-28 212736" src="https://github.com/user-attachments/assets/3ae941ae-3d58-46fd-babc-743f97536847" />

<img width="610" height="334" alt="image" src="https://github.com/user-attachments/assets/1e309e83-ba72-4e0c-9687-138af542b921" />
<img width="633" height="344" alt="image" src="https://github.com/user-attachments/assets/3388b9b5-eeb6-4790-9d1a-7e25c6ff96fc" />


# why did i make this?
basically i wanted a way to monitor the temperature and humidity of my room because i needed to know these factors because high humidity would mess with my 3D printer and laptop so i built Desk box 
Deskbox is a simple device which senses the temp and humidity using a DHT 11 and uses and ESP32 to process the data and then output is displayed ontu a 1.3 inch OLED display 

This device has 2 modes one is live data reading through the DHT 11 and second is fetching the temperature humidity and wind speed using a opneweather API 

You can toggle between these two modes using a touch sensor rightb between the dht11 and OLED display

# Hardware part
This build contains a DHt 11 humidity and temperature sensor an OLED display and an ESP32 
The DHT 11 read using it's DHT.h library the OLED is configured using adafruits Adafruit_SSD1306 library 
Connect the DHT 11 VCC to 3v3 
                  GND to GND
                  DAT to D15
                  
   1.3 inch OLED     VCC to 3v3 
                 GND to GND 
                 SDA to D21
                 SCL to D22

 Touch Sensor VCC to 3v3 
              GND to GND 
              SIG to D27

# Software Part 
After soldering all the connections move on to downlaoding the code fomr the Repo inside the CODE folder and then Open it in your Arduino IDE and then select your Specific ESP32 board i am suing an ESP32 Dev kit module then downaload all the libraries from the arduino library option 
Then before uploading the code to your esp32 chang the latitude and longitude inside the APi link* to your exact latitude and longitude and also replace the Wifi SSID and Wifi KEy with your Wifi's ssid and password 
after that hit upload on the code and you should see the oled screen booting up and showing the readings from the DHT11 sensor 
Now if you touch the touch sensor once the reading will change from Live data to API data 
basically you can toggle between them on them using the touch sensor

# 3D print and project Assmebly 
now you can downaload the files inside the 3D printable files folder inside the CAD directory 
Then after 3D printing them or getting them 3D printed you need to take the esp32 and then screw it down inside the bottom enclosure and then use M2 screws to screw down the display inside the frame and then you need to friction fit the DHT 11 inside i't place and then do the same for the touch sensor
feel free to use hot glue if they keep on coming out
after you got all the components in place you need to start take the top and bottom enclosure and then screw them both down and then connect the usb to your esp32 via the provided hole 
and then VOILA!!!
You have successfull made yourself a desk box 

# BOM
| Item | Qty | Est. Cost (USD) | Notes |
| :--- | :---: | :---: | :--- |
| ESP32 Dev Board | 1 | $4.00 – $7.00 | Main microcontroller |
| DHT11 Temperature & Humidity Sensor | 1 | $1.50 – $3.00 | Room temp & humidity sensor (`GPIO 15`) |
| 1.3 inch OLED Display | 1 | $2.50 – $5.00 | 128×64 display (`SDA = GPIO 21`, `SCL = GPIO 22`) |
| 3D-Printed Enclosure (~40g filament) | 1 set (~40 g) | $0.50 – $1.50 | Custom Fusion 360 case (~40 g filament usage) |
| **Rough Total** | | **$8.50 – $18.00** | Replace with exact vendor links & prices in `BOM.csv` |
