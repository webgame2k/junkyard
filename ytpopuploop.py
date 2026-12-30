# Hourly Youtube Popup

import os
import webbrowser
import time

yt_watch = "https://www.youtube.com/watch?v="
id = input("Enter Youtube Video ID to open every hour: ")
if len(id) == 11:
    print(id)
    print("Video Set!")
    #while True:
        #time.sleep(3600)
        #print("A hour has passed, opening URL.")
        #webbrowser.open_new_tab(f"{yt-watch}{id}")
else:
    print("Invalid ID")
    