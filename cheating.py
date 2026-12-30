#########################################################################
# Shortcut to Edge Browser that auto searchs after a second
#########################################################################
# this was programmed while i had the shortcut binded to e.
#########################################################################

import random
import subprocess
import time
import pyautogui
import keyboard
import os

searchTerms = ["cats", "dogs", "fortnite vbucks"]   

# doesnt work
os.system('echo MSGBOX "Program Started up",  vbOKOnly + vbInformation, "OK" > %temp%\TEMPmessage.vbs')

# Step 1: Open the program (e.g., Notepad)
# Use the exact executable name or the full path to the .exe file
while True: 
    try:
        if keyboard.is_pressed('`'):  # if key 'e' is pressed 
            process = subprocess.Popen('C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe')

            # Step 2: Pause to let the application fully load and focus
            time.sleep(1)
            
            # Step 3: Type your text
            # 'interval'E adds a slight delay between keys to simulate human typing
            # pyautogui.write('Hello! This text was typed automatically by Python.', interval=0.1)
            pyautogui.write(random.choice(searchTerms))

            # Step 4: Press special keys if needed (like Enter)
            pyautogui.press('enter')

            time.sleep(1)

            #pyautogui.press('e') # doesnt even work

            process.kill()

    except:
        #break  # if user pressed a key other than the given key the loop will break
        os.system('echo MSGBOX "Program Terminated",  vbOKOnly + vbInformation, "OK" > %temp%\TEMPmessage.vbs')