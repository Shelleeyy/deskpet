import serial
import google.generativeai as genai
import time
from dotenv import load_dotenv
import os
import random

# Load environment variables
load_dotenv()

# --- CONFIGURATION ---
GOOGLE_API_KEY = os.getenv('GOOGLE_API_KEY', 'AIzaSyCocE4ukcdWErnrFpduttXhs_zkj730rAc')
SERIAL_PORT = 'COM3'  # Change this to match your Arduino port
BAUD_RATE = 9600

# Setup Gemini
genai.configure(api_key=GOOGLE_API_KEY)
model = genai.GenerativeModel('gemini-1.5-flash')

# Pet personality
pet_mood = "sleeping"  # sleeping, neutral, happy, mad
tap_count_global = 0

def get_pet_response(mood="neutral"):
    """Get AI response based on pet's current mood"""
    prompts = {
        "wake": "You are a sleepy desk pet cat. Someone just woke you up from sleep. Give a 1-sentence, very short, cute, drowsy response like yawning or stretching.",
        "happy": "You are a happy desk pet cat being petted/rubbed. Someone is petting you nicely. Give a 1-sentence, very short, cute, purring/content response.",
        "mad": "You are an annoyed desk pet cat. Someone tapped you too many times and you're irritated! Give a 1-sentence, very short, cute but grumpy/annoyed response.",
        "neutral": "You are a friendly desk pet cat. Someone touched you. Give a 1-sentence, very short, cute response.",
        "sleeping": "You are a sleeping desk pet cat. Give a 1-sentence response about sleeping or dreaming."
    }
    
    prompt = prompts.get(mood, prompts["neutral"])
    
    try:
        response = model.generate_content(prompt)
        return response.text.strip()
    except Exception as e:
        return f"*meow* {e}"

def send_command(ser, command):
    """Send command to Arduino"""
    ser.write((command + '\n').encode())
    print(f"→ Sent to Arduino: {command}")

def send_message(ser, message):
    """Send AI message to display on LCD"""
    # Truncate to 16 characters for LCD
    short_msg = message[:16]
    send_command(ser, f"MSG:{short_msg}")

def main():
    global pet_mood, tap_count_global
    
    print("=" * 50)
    print("🐱 DeskPet Cat Controller Starting...")
    print("=" * 50)
    print("Touch Interactions:")
    print("  • Touch sleeping cat → Wakes up")
    print("  • Rub the screen → Cat becomes happy")
    print("  • Tap 3+ times quickly → Cat gets mad")
    print("=" * 50)
    
    # Connect to Arduino
    try:
        ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)
        time.sleep(2)  # Wait for connection
        print(f"✓ Connected to Arduino on {SERIAL_PORT}")
        print("✓ Touch the SenseCAP screen to interact!")
        print("-" * 50)
    except Exception as e:
        print(f"✗ Error: Can't connect to {SERIAL_PORT}")
        print(f"  {e}")
        print("\nTroubleshooting:")
        print("  1. Check if Arduino is plugged in")
        print("  2. Verify COM port in Device Manager")
        print("  3. Update SERIAL_PORT in this script")
        exit()
    
    # Main loop
    while True:
        try:
            if ser.in_waiting > 0:
                line = ser.readline().decode('utf-8').strip()
                
                # Print all Arduino messages
                if line and not line.startswith("TOUCH:") and not line.startswith("STATE:"):
                    print(f"← Arduino: {line}")
                
                # Handle touch events
                if line.startswith("TOUCH:"):
                    touch_type = line.split(":")[1]
                    
                    print(f"\n{'='*50}")
                    print(f"👆 Touch Detected: {touch_type}")
                    print(f"{'='*50}")
                    
                    # Determine mood based on touch type
                    if touch_type == "WAKE":
                        pet_mood = "wake"
                        send_command(ser, 'W')  # Wake up
                        print("😴 → 😺 Cat is waking up!")
                        
                    elif touch_type == "RUB":
                        pet_mood = "happy"
                        send_command(ser, 'H')  # Happy
                        print("😺 → 😸 Cat is happy! Purring...")
                        
                    elif touch_type == "MAD":
                        pet_mood = "mad"
                        send_command(ser, 'M')  # Mad
                        print("😺 → 😾 Cat is annoyed! Too many taps!")
                    
                    # Get AI response
                    print("🤖 Asking AI...")
                    ai_response = get_pet_response(pet_mood)
                    print(f"💬 Cat says: \"{ai_response}\"")
                    
                    print(f"{'='*50}\n")
                
                # Handle state changes
                elif line.startswith("STATE:"):
                    state = line.split(":")[1]
                    if state == "SLEEP":
                        print("😺 → 😴 Cat fell asleep...")
                        pet_mood = "sleeping"
        
        except KeyboardInterrupt:
            print("\n\n👋 Shutting down DeskPet...")
            send_command(ser, 's')  # Put pet to sleep
            ser.close()
            print("✓ Goodbye!")
            break
        
        except Exception as e:
            print(f"⚠ Error: {e}")
            time.sleep(1)

if __name__ == "__main__":
    main()