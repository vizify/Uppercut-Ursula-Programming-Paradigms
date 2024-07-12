import sys
from pokemon import Trainer, Pokemon, TeamRocket 
import os

script_directory = os.path.dirname(os.path.abspath(__file__))
os.chdir(script_directory)

sacha = Trainer()

try:
    with open("world.txt", "r") as f:
        world = f.read()
except Exception:
    print("ERROR : no world.txt file found, exiting ...")
    sys.exit()

try:
    print(" Wandering in the high grass ...")
    sacha.encounter(world)
    Pokemon.infos()
    TeamRocket.infos()
except Exception as e:
    print(e)