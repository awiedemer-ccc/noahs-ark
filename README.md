# Noah's Ark

## Specification:

The scenario is this: you are on Noah's ark with a set of animals. As the months pass, the
animals begin to breed. You need to keep track of your animal inventory down below.
The ark has 3 types of animals: mammals, birds, and fish. Your program should have at least 2
kinds of mammals (cat, dog), 2 kinds of fish (goldfish, shark), and 2 kinds of birds (eagle,
parakeet). You should start the program with 2 animals of each species on the ark, one male
and one female, for a total of 12 animals.
The program should give you a menu such as follows:
You have been on the ark for 11 months. Would you like to:
1 - Let another month pass
2 - Check inventory
3 - Quit
If you let another month pass, all of the animals on the ark are aged by a month. Each female
animal in heat gives birth to another animal of the same species. You will then get the same
menu:
You have been on the ark for 12 months. Would you like to:
1 - Let another month pass
2 - Check inventory
3 - Quit
If you choose 2, you should see something like this:
Animal #1: I am a female cat, 12 months old
Animal #2: I am a male cat, 12 months old
Animal #3: I am a male cat, 0 months old
Animal #4 I am a male shark, 12 months old
Animal #5: I am a female shark, 12 months old
Animal #6: I am a male shark, 6 months old
.........
All female mammals give birth once every 12 months. All female fish give birth once every 6 months.
All female birds give birth once every 9 months.

Simulation ends after 36 months - user wins if no species are extinct and the ark is under capacity
User loses if:
ark is over capacity at the end of the simulation OR
a species has gone extinct (defined as lacking a member of either defined sex).

## Complation and Build Notes:
### On Linux:
- In project directory, run in terminal:
- `g++ -c main.cpp -Wall`
- `g++ -o ark main.o`
- `./ark`
### On Windows:
- Open in IDE
- Click "Compile and Run"



## How to Play:

You are on Noah's Ark with two of every animal. The animals start at 0 years old and age as time passes, up to a point where they die of old age!
Not to worry, though - they can also reproduce, and will do so on their own so long as there is at least one male and one female of the species.
The animals also eat. You start with some food, but will need to recover more food from the floodwater or risk having your flock starve!

When you start the game, you will be prompted to load from a save file. Entering "y" will search the directory in which the program is compiled for a CSV (comma-separated-value) save file, and load a save from that file if one is found. If no save file is found, or if you enter "n," the program will start a new game. "y/n" inputs are always case sensitive.

At the start of a new game one male and one female of every type of animal (or at least every type of animal in the species list) are herded onto the boat. There are two species of animal for each "kingdom" - mammals (cats and dogs) eat kibble and reproduce every 12 months, birds (eagles and parakeets) eat birdseed and reproduce every 9 months, and fish (sharks and goldfish) eat fish food and reproduce every 6 months. You begin with 60 units of food for each kingdom, and each animal consumes one unit of its associated food per month. Mammals live the longest, and fish are the shortest-lived animals, but there is always an element of randomness in when animals die of old age.

Once the Ark has boarded its initial inhabitants, the floodgates of Heaven open and your sacred task begins. You will be presented with six options:

1 - Let another month pass

This advances time, bringing the day when the floodwaters recede closer - but also requiring your flock to feed, and age. If you have insufficient food for the population of the ark, you will be alerted to this fact and asked if you are sure you wish to continue.

2 - Check inventory

This displays the population of the ark, in the following format:

     Animal number <index number of the animal> is a <age of the animal> month old <sex of the animal> <species of the animal>
     <status of the animal>
     
Young animals may be especially energetic, while older animals will start showing their age some months before senescence. Animals that look sickly are unlikely to survive the next month, while animals that look hungry have a chance of starving to death unless their condition is remedied before the next month.

3 - Check food stores

This displays the food stores of the Ark. One unit of food is used per animal per month.

4 - Fish for more food

Where would we be as a society without the humble fishing minigame? In your case the answer is *hungry.* You start with some food, but more will need to be scavenged from your surroundings if you are to feed your flock for the duration of the flood. Fishing has a random chance of creating food for mammals, birds, fish, or all three. Of course, not everything in the floodwater is edible, but have faith in the LORD and He will provide for you in times of dire need. You may even happen upon other survivors of the flood.

5 - Save game

This saves the game out to a CSV file, allowing you to pick it up later if need be. Changes to this file are highly likely to break things or lead to unintended results, so please do not tamper with your save data (this is, at any rate, cheating).

6 - Quit game

This prompts you to save before exiting the game. Quitting without saving is sometimes advantageous if you are in an unwinnable situation (if, for instance, the last surviving members of a species are on the verge of death and unlikely to reproduce before succumbing to old age).

Options are selected by inputting the number that precedes them, then pressing the Enter key. The program is set up to reject invalid input, including the given numbers if a space precedes or follows them.

It is highly recommended to check your inventory and food stores before advancing to the next month to avoid any surprises, and to save your game often lest you be caught in an unwinnable situation with no recourse.

If you can keep your flock alive for 36 months, you will win the game. If any species goes extinct, you will lose. Either way, once a game ends, you will be prompted to either start another, or exit.

## Thanks for Playing!
