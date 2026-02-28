import google.generativeai as genai

# key
genai.configure(api_key="AIzaSyCocE4ukcdWErnrFpduttXhs_zkj730rAc")
model = genai.GenerativeModel('gemini-3-flash-preview')

print("Testing Gemini...")
try:
    response = model.generate_content("Say hello! You are a desk pet.")
    print(f"AI Response: {response.text}")
    print(" AI is working!")
except Exception as e:
    print(f" AI Failed: {e}")