import pyttsx3

text = input("Enter what to say: ")
print(text)
pyttsx3.speak(text)
print("Speech done.")
