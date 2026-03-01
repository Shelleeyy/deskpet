import serial
import google.generativeai as genai
import time
from dotenv import load_dotenv
from elevenlabs.client import ElevenLabs
from elevenlabs.play import play
import os
# --- CONFIGURATION ---
GOOGLE_API_KEY = "AIzaSyCocE4ukcdWErnrFpduttXhs_zkj730rAc"


SERIAL_PORT = 'COM3' 
BAUD_RATE = 9600



# Setup Gemini
genai.configure(api_key=GOOGLE_API_KEY)
model = genai.GenerativeModel('gemini-1.5-flash')




def get_happy_response():
    prompt = "You are a tiny, helpful desk pet. Someone just touched your screen. Give a 1-sentence, very short, cute, happy reaction."
    try:
        response = model.generate_content(prompt)
        return response.text.strip()
    except Exception as e:
        return f"{e}"

def get_mad_response():
    prompt = "You are a tiny, helpful desk pet. Someone just touched your screen. Give a 1-sentence, very short, cute, mad reaction."
    try:
        response = model.generate_content(prompt)
        return response.text.strip()
    except Exception as e:
        return f"{e}"


try:
    ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)
    #wait for connection    
    time.sleep(2) 
    print(f"connected to {SERIAL_PORT}")
except:
    print(f"error cant connect to {SERIAL_PORT}")
    exit()

print("waiting for a touch")

while True:
    if ser.in_waiting > 0:
        line = ser.readline().decode('utf-8').strip()
        print(line)

        if line == "TRIGGER_AI":
            print("Screen Touched...")
            #wakes up 
            ser.write(b'W')

            ai_saying = get_happy_response()
            print(f"{ai_saying}")
            
            time.sleep(10)
            #sleeps after 10 seconds
            ser.write(b'sleep')
            # Send a command back to Arduino to trigger a physical action
            # 'H' for Happy/High action
            ser.write(b'H')