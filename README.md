# Desk-Box
So desk box is a small device with an esp32 and a DHT 11 temperature and humidity sensor which will display the temp and humidity inside my room on a TFT Display. This is mainly monitor the humidity when working in my room and see if it is under control and not above certain limits which may hard my laptop and 3d printer.

# why did i make this?
basically i wanted a way to monitor the temperature and humidity of my room because i needed to know these factors because high humidity would mess with my 3D printer and laptop so i built Desk box 
Deskbox is a simple device which senses the temp and humidity using a DHT 11 and uses and ESP32 to process the data and then output is displayed ontu a 0.96 inch OLED display 

This device has 2 modes one is live data reading through the DHT 11 and second is fetching the temperature humidity and wind speed using a opneweather API 

You can toggle between these two modes using a touch sensor rightb between the dht11 and OLED display
