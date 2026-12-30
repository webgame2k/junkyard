# HTML Source Code Downloader
#############################################
# basic program that grabs the HTML source code of an
# website and downloads it onto your machine
#############################################
# Planned features
### - Preventation of non-URLs being entered
### - Ability to save multiple files
### - Stylization ?
# - K.A.

import os
import random
import webbrowser
import sys
import requests
from colorama import Fore, Back, Style # colored text

thefile = "src.txt"

os.system("title HTML Source Code Downloader")

url = input("Enter URL: ")

# Grabs the source
src = requests.get(url)

# Attempt to create the file
try:
    ## Creates the file through exclusive creation mode (x)
    with open(thefile, "w") as file:
            file.write(src.text)
            print("Source code for has been saved.")
# Error
except Exception as e:
        print(f"An error occurred: {e}")