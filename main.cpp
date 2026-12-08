/*
  CIS 142 - Assignment 8 (Noah's Ark)
 August Wiedemer
 Due December 10th, 2026
 */

#include <iostream>
#include <ctime>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <string>
using namespace std;

/*The scenario is this: you are on Noah's ark with a set of animals. As the months pass, the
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
All female birds give birth once every 9 months.*/
/*TODO:
weighted random number generation for maxAge?
add input validation for some instances of userInput =="y" or "n"


Simulation ends after 36 months - user wins if no species are extinct and the ark is under capacity
User loses if:
ark is over capacity at the end of the simulation OR
a species has gone extinct (defined as lacking a member of either defined sex)*/
class animal{
private:
  string sex;
  string species;
  string kingdom;
  int age=0;
  int maxAge;
  bool isHungry=0;
public:
  animal(string sx,string sp){
    //constructor used for initializeSpecies
    sex = sx;
    species = sp;
    setKingdom();
    setMaxAge();
  }
  animal(string sx, string sp, int y, int z){
    //constructor used to load from file
    sex = sx;
    species = sp;
    age = y;
    maxAge = z;
    setKingdom();
  }
  animal(string sp){
    //constructor used for newborn animals
    setRandomSex();
    species = sp;
    setKingdom();
    setMaxAge();
  }
  void setKingdom(){
    //determines which of the three specified kingdoms an animal belongs to. used for doPregnancy and setMaxAge
    if(species == "cat" or species =="dog"){
      kingdom="mammal";
    }
    else if(species=="parakeet" or species == "eagle"){
      kingdom="bird";
    }
    else if(species=="shark" or species=="goldfish"){
      kingdom="fish";
    }
    else{
      kingdom="unknown";
    }
  }
  void setRandomSex(){
    //runs once, in the constructor
    //sex is determined randomly, as in real life
    int coinflip = rand()%2;
    if(coinflip==0){
      sex = "male";
    }
    else{
      sex = "female";
    }
  }
  void setSex(string s){
    if(s=="male" or s=="female"){
      sex = s;
    }
    else{
      cout<<"ERROR: unhandled sex"<<endl;
    }
  }
  string getSpecies(){
    return species;
  }
  string getSex(){
    return sex;
  }
  int getAge(){
    return age;
  }
  void doAge(){
    age++;
  }
  virtual void setMaxAge(){
    //determines age at which an animal dies
    maxAge = rand()%12+24;
    if(kingdom=="mammal"){
      maxAge+=5;
    }
    else if(kingdom=="bird"){
      maxAge-=1;
    }
    else if(kingdom=="fish"){
      maxAge+=rand()%12-rand()%12;
    }
  }
  void getInfo(){
    cout<<age<<" month old "<<sex<<" "<<species<<"."<<endl;
  }
  int getMaxAge(){
    return maxAge;
  }
  string getKingdom(){
    return kingdom;
  }
  bool isStarving(){
    return isHungry;
  }
  void hunger(){
    isHungry=1;
  }
  void feed(){
    isHungry=0;
  }
  bool doPregnancy(){
    if(kingdom=="mammal" and age%12==0){
      return 1;
    }
    else if(kingdom=="bird" and age%9==0){
      return 1;
    }
    else if(kingdom=="fish" and age%6==0){
      return 1;
    }
    return 0;
  }


};






class ark{
private:
  unsigned int capacity = 50; //will not do reproduction if population is greater than this number
  string fn = "theArk.csv"; //specifies file to save to
  vector<animal> population; //contains all the animals currently on the ark
  vector<string> species{"cat", "dog", "eagle", "parakeet", "shark", "goldfish"}; //used for species initialization and checking extinction status
  vector<string> extinct_species;
  int month=0;
  int diceroll;
  //food:
  //currently start with insufficient food, need to fish up 12 servings of each, plus enough to feed newborns. this may change based on game balance considerations.
  long unsigned int kibble=60;
  long unsigned int birdseed=60;
  long unsigned int fishfood=60;
  long unsigned int timesfished=0; //used for weighting fishing minigame odds
  //kingdomcounts used to calculate food expenditures and for population information
  long unsigned int mammalcount=0;
  long unsigned int birdcount=0;
  long unsigned int fishcount=0;
public:
  ark(){
  }
  int getPop(){
    return population.size();
  }
  void addAnimal(string sex, string species){
    //used for initial species creation (need exactly one male and female of each species, so cannot leave sex up to random chance)
    animal companion(sex, species);
    population.push_back(companion);
    catAnimal(companion);
  }
  void decatAnimal(animal companion){ //ensures dead animals don't eat food
    if(companion.getKingdom()=="mammal"){
      mammalcount--;
    }
    else if(companion.getKingdom()=="bird"){
      birdcount--;
    }
    else if(companion.getKingdom()=="fish"){
      fishcount--;
    }
  }
  void catAnimal(animal companion){ //allows food usage predictions
    if(companion.getKingdom()=="mammal"){
      mammalcount++;
    }
    else if(companion.getKingdom()=="bird"){
      birdcount++;
    }
    else if(companion.getKingdom()=="fish"){
      fishcount++;
    }
  }
  void addOldAnimal(string sex, string species, int age, int maxAge){
    //used for loading animals from save file
    animal companion(sex, species, age, maxAge);
    population.push_back(companion);
    catAnimal(companion);
  }
  void birthAnimal(string species, int i){
    //used to create new animals after the start of the game
    animal companion(species);
    population.emplace(population.begin() + i +1, companion);
    cout<<"\tA "<<companion.getSex()<<" "<<companion.getSpecies()<<" was born!"<<endl;
    catAnimal(companion);
  }
  int getCurrentMonth(){
    //used to end game
    return month;
  }
  void nextMonth(){
    string userInput;
    bool willSomethingStarve=0;
    //allow user to abort nextMonth and spend time fishing if animals would starve
    if(kibble<=mammalcount){
      cout<<"\tOut of kibble!"<<endl;
      willSomethingStarve=1;
    }
    if(birdseed<=birdcount){
      cout<<"\tOut of birdseed!"<<endl;
      willSomethingStarve=1;
    }
    if(fishfood<=fishcount){
      cout<<"\tOut of fish food!"<<endl;
      willSomethingStarve=1;
    }
    if(willSomethingStarve==1){
      cout<<"You are out of at least one type of food, really go to the next month? y/n:"<<endl<<">";
      getline(cin,userInput);
      if(userInput=="n"){
        return;
      }
    }
    //increment month counter
    month++;
    string iKingdom;//stores kingdom of current member of population - makes it eat the right kind of food. could just subtract kingdomcount but this could potentially lead to negative food quantities
    for(int i=0;i<getPop();i++){
      //store kingdom of animal
      iKingdom=population.at(i).getKingdom();
      //increment animal's age
      population.at(i).doAge();
      //old animals die before anything else
      if(population.at(i).getAge()==population.at(i).getMaxAge()){
        kill(i);
      }
      //females can make more of their own species if a male is present and doPregnancy isn't on cooldown
      else if(population.at(i).getSex()=="female" and population.at(i).doPregnancy()==1 and population.size()<50){
        for(int j=0;j<getPop();j++){
          //check if a male of animal's species is present on the ark
          if(population.at(j).getSex()=="male" and population.at(j).getSpecies()==population.at(i).getSpecies()){
            birthAnimal(population.at(i).getSpecies(), i);
            break;//prevents doing birthAnimal for *every* male of a species
          }
        }
      }
      //eat food if it is present
      if(iKingdom=="mammal" and kibble>0){
          kibble--;
      }
      else if(iKingdom=="bird" and birdseed>0){
        birdseed--;
      }
      else if(iKingdom=="fish" and fishfood>0){
        fishfood--;
      }
      //if food not present, animal is starving and has a chance to die
      else{
        population.at(i).hunger();
      }
      //random chance of animals which are starving dying of starvation
      if(population.at(i).isStarving()==1 and rand()%3==0){
        kill(i);
      }
    }
  }
  void initializeSpecies(){
    //create initial pairings for each species
    for(long unsigned int i=0; i<species.size(); i++){
      addAnimal("male", species.at(i));
      addAnimal("female", species.at(i));
    }
  }
  void toFile(){
    //writes ark's information to a csv file
    /*
      Format:
      month (int)
      servings of mammal food (int)
      servings of bird food (int)
      servings of fish food (int)
      how many times has the user played the fishing minigame this month (int)
      for each population member:species(string),sex(string),age(int),maxAge(int)

     */
    fstream fout;
    string ui;
    string species;
    string sex;
    int age;
    int maxAge;
    cout<<"Saving...";
    fout.open(fn, ios::out|ios::trunc);
    //write non-population ark members to file
    fout<<month<<"\n";
    fout<<kibble<<"\n";
    fout<<birdseed<<"\n";
    fout<<fishfood<<"\n";
    fout<<timesfished<<"\n";
    for(auto i = 0; i<getPop(); i++){
      //write every population member's info to a csv file
      species = population.at(i).getSpecies();
      sex = population.at(i).getSex();
      age = population.at(i).getAge();
      maxAge = population.at(i).getMaxAge();
      fout<<species<<","
      <<sex<<","
      <<age<<","
      <<maxAge<<"\n";
    }
  }

  int fromFile(){
    //reads a file written by toFile (format specified in toFile comment)
    fstream fin;
    fin.open(fn, ios::in);
    if(!fin.is_open()){
      cout<<"No save game found"<<endl;
      return 0;
    }
    else{
      string line, element, temp, temp1, temp2;
      int tempint1, tempint2;
      vector<string>row;
      //read ark attributes from a csv file
      getline(fin,line);
      month=stoi(line);
      getline(fin,line);
      kibble=stoi(line);
      getline(fin,line);
      birdseed=stoi(line);
      getline(fin,line);
      fishfood=stoi(line);
      getline(fin,line);
      timesfished=stoi(line);
      //read population attributes from csv file
      while(!fin.eof()){
        if(row.empty()==false){
          row.clear();
        }
        getline(fin, line);
        stringstream s(line);
        while(getline(s, element, ',')){
          row.push_back(element);
        }
        if(row.empty()==true){
          return 1;
        }
        temp1 = row[1];
        temp2 = row[0];
        tempint1 = stoi(row[2]);
        tempint2 = stoi(row[3]);
        addOldAnimal(temp1, temp2, tempint1, tempint2);
        if(find(species.begin(), species.end(), temp2) == species.end()){
          species.push_back(temp2);
        }
      }
    }
    return 0;
  }

  bool isExtinct(){
    //Check if any species is extinct
    extinct_species = species;
    bool isMaleOfSpecies=false;
    bool isFemaleOfSpecies=false;
    for(int i=species.size()-1;i>=0;--i){
      //counts down from the end of the species vector to the beginning
      for(int j=population.size()-1;j>=0;j--){
        //iterates through population and compares to species
        if(population.at(j).getSpecies()==extinct_species.at(i) and population.at(j).getSex()=="female"){
          //check if there is female of species
          isFemaleOfSpecies=true;
        }
        else if(population.at(j).getSpecies()==extinct_species.at(i) and population.at(j).getSex()=="male"){
          //check if there is male of species
          isMaleOfSpecies=true;
        }
      }
      if(isMaleOfSpecies==true and isFemaleOfSpecies==true){
        //erases species from extinct species if both male and female of species are on the ark
        extinct_species.erase(find(extinct_species.begin(), extinct_species.end(), extinct_species.at(i)));
        isMaleOfSpecies=false;
        isFemaleOfSpecies=false;
      }
      else{}
    }
    if(extinct_species.empty()!=true){
      for(long unsigned int i=0;i<extinct_species.size();i++){
        cout<<"\tThe last "<<extinct_species.at(i);
        diceroll = rand()%9;
        //prints random extinction message to prevent monotony if multiple species go extinct at once
        if(diceroll== 0){
          cout<<" has passed away."<<endl;
        }
        else if(diceroll == 1){
          cout<<" expires."<<endl;
        }
        else if (diceroll == 2){
          cout<<" has ceased to be."<<endl;
        }
        else if(diceroll == 3){
          cout<<" has gone to be with the LORD."<<endl;
        }
        else{
          cout<<" takes the way of all flesh."<<endl;
        }
      }
      cout<<"\tYou have failed in your sacred task..."<<endl;//
      cout<<"\tSurvived "<<month<<" months."<<endl;
      return 1;
    }
    else{
      return 0;
    }
  }
  void getFood(){
    //tells user how much food they have
    cout<<"\tYou currently have "<<kibble<<" servings of kibble, "<<birdseed<<" servings of bird food, and "<<fishfood<<" servings of fish food."<<endl;
  }
  void goFish(){
    //essentially a lottery, if player wins they get a random type of food.
    //also contains some less edible prizes
    diceroll=rand()%(7+timesfished/3);//worse odds as player uses this option more, up to a point
    timesfished++;
    if(timesfished>=10){
      //limits the number of times player can fish per month
      timesfished=0;
      cout<<"You spend the entire month fishing!"<<endl;
      nextMonth();
    }
    cout<<"\t";
    //player always receives food of a certain type if their current stock is insufficient to feed their party
    if(diceroll==0 or diceroll==1 or fishfood<=fishcount){
      //winning should be relatively common
      cout<<"You fish up some seaweed!"<<endl;
      cout<<"\tThis should be suitable food for the aquatic members of your party."<<endl;
      fishfood+=(rand()%population.size())/2+1;
    }
    else if(diceroll==1 or diceroll==2 or birdseed<=birdcount){
      cout<<"You fish up some seeds!"<<endl;
      cout<<"\tThis should be suitable food for the avian members of your party."<<endl;
      birdseed+=(rand()%population.size())/2+1;
    }
    else if(diceroll==3 or diceroll==4 or kibble<=mammalcount){
      cout<<"You fish up a bag of Kibbles and Bits!"<<endl;
      cout<<"\tThis should be suitable food for the mammalian members of your party."<<endl;
      kibble+=(rand()%population.size())/2+1;
    }
    else if(diceroll==5){
      //relatively rare manna from heaven option that feeds everything. 
      cout<<"You fish up a sack."<<endl;
      cout<<"\tInside is a mix of fishfood, kibble, and birdseed!"<<endl;
      cout<<"\tThere's a little something in this for every member of your party!"<<endl;
      kibble+=20;
      birdseed+=20;
      fishfood+=20;
    }
    else{
      cout<<"You fish up a sack."<<endl;
      diceroll=rand()%3;
      cout<<"\t";
      if(diceroll==0){
        cout<<"There's a large quantity of antediluvian currency inside, which is now completely worthless."<<endl;
        cout<<"\tIt isn't edible."<<endl;
      }
      else if(diceroll==1){
        //might get player out of unwinnable situations but is entirely luck-based. initially 1 in 21 chance, gets more common as player fishes more
        cout<<"There's a juvenile animal inside!"<<endl;
        diceroll=rand()%population.size();
        birthAnimal(population.at(diceroll-1).getSpecies(), diceroll);
      }
      else{
        cout<<"There's a small amount of low-quality copper, and some tablets containing complaints about the low quality of the copper."<<endl;
        cout<<"\tIt isn't edible."<<endl;
      }
    }
  }

  void printInventory(){
    //iterates through population and prints info of every animal using getInfo()
    //special messages if animal is starving or nearing maxAge
    cout<<"\tThere are "<<population.size()<<" animals aboard the ark."<<endl;
    cout<<"\t"<<mammalcount<<" are mammals, "<<birdcount<<" are birds, and "<<fishcount<<" are fish."<<endl;
    for(long unsigned int i=0;i<population.size();i++){
      cout<<"\tAnimal number "<<i+1<<" is a ";
      population.at(i).getInfo();
      cout<<"\t";
      if(population.at(i).isStarving()==1){
        cout<<"It looks hungry."<<endl;
      }
      else if(population.at(i).getAge()<=population.at(i).getMaxAge()-5){
        if((rand()%10==0)){
          cout<<"It's quite hyperactive!"<<endl;//no effect on gameplay, just for flavor
        }
        else{
          cout<<"It looks healthy."<<endl;
        }
      }
      else if(population.at(i).getAge()>=population.at(i).getMaxAge()-5 and population.at(i).getAge()<population.at(i).getMaxAge()-1){
        cout<<"It's not as spry as it used to be."<<endl;//warns user that animal is nearing maxAge
      }
      else{
        //warns user that animal has reached maxAge
        cout<<"It looks sickly..."<<endl;
      }
    }
  }

  void kill(int q){
    //removes animal from foodlist and population
    decatAnimal(population.at(q));
    cout<<"\tA "<<population.at(q).getAge()<<"month old "<<population.at(q).getSex()<<" "<<population.at(q).getSpecies()<<" has past away..."<<endl;
    population.at(q).~animal();
    population.erase(population.begin()+q);
  }

  void reset(){
    //resets Ark to initial state, allowing user to play again
    month=0;
    population.clear();
    kibble=60;
    birdseed=60;
    fishfood=60;
    timesfished=0;
    mammalcount=0;
    birdcount=0;
    fishcount=0;
  }

};



void intro(ark *Ark, bool hasPlayedPrev){//loads game state or runs first-play intro if no game is loaded
  if(hasPlayedPrev==0){
    cout<<"Load save? y/n:"<<endl<<">";
    string userInput;
    getline(cin, userInput);
    if(userInput=="y"){
      if(Ark->fromFile()==1){
        return;
      }
      else{
        cout<<"Running initial setup..."<<endl;
      }
    }
  }
  //intro text taken from Genesis 6 and 7 (NIV)
  //max 124 chars before inelegant line wrapping occurs
  cout<<"You are a righteous man, blameless among the people of your time,  on a corrupt earth filled with violence."<<endl<<"Suddenly, one day, the angel of the LORD appears to you."<<endl;
  cout<<"The angel says to you, \"The LORD will soon put an end to all people, for the earth is filled with violence because of them.\""<<endl<<"\"Surely He will destroy both them and the earth.\""<<endl;
  cout<<"\"So build yourself an ark three hundred cubits long, and go into the ark,\""<<endl<<"\"and He will establish His covenant with you.\""<<endl;
  cout<<"\"Two of every kind of bird, of every kind of animal and of every kind of creature\""<<endl<<"\"that moves along the ground will come to you to be kept alive.\""<<endl;
  cout<<"\"Seven days from now, He will send rain on the earth for forty days and forty nights,\""<<endl<<"\"and will wipe from the earth every living creature He has made.\""<<endl;
  cout<<"Then the angel of the LORD departs from you."<<endl;
  cout<< "Being righteous, and blameless among the people of your time, you do everything just as God has commanded you."<<endl;
  cout<<"Seven days hence, on the seventeenth day of the second month of the six hundredth year of your life,"<<endl<<"all the springs of the great deep burst forth, and the floodgates of the heavens open."<<endl;
  cout<<"As promised, two of every kind of bird, mammal, and fish have come to you to be kept alive."<<endl<<"You must ensure they remain so until the waters recede!"<<endl;
  Ark->initializeSpecies();//creates two of every animal in <species>
}



bool game_loop(ark *Ark){
  //iterates until player loses or 36 months have passed
  bool didIWin = 0; //set to 1 after 36 months
  bool isGodHappy=1;
  string userInput;
  while(didIWin==0 and isGodHappy==1){
    bool isExtinct=Ark->isExtinct();
    int month=Ark->getCurrentMonth();
    if(isExtinct==0 and month>=36){
      didIWin=1;
      break;
      //win state
    }
    else{
      //menu as given in the assignment specifications, with food
      cout<<"You have been on the ark for "<<Ark->getCurrentMonth()+1<<" months. Would you like to:"<<endl;
      cout<<"1 - Let another month pass"<<endl;
      cout<<"2 - Check inventory"<<endl;
      cout<<"3 - Check food stores"<<endl;
      cout<<"4 - Fish for more food"<<endl;
      cout<<"5 - Save game"<<endl;
      cout<<"6 - Quit game"<<endl;
      cout<<">";
      getline(cin, userInput);
      if(userInput.length() != 1){
        cout<<"\tInvalid input!"<<endl;
        continue;
      }
      else if(userInput == "1"){
        Ark->nextMonth();
        isGodHappy = !Ark->isExtinct();
        continue;
      }
      else if(userInput == "2"){
        Ark->printInventory();
      }
      else if(userInput == "5"){
        Ark->toFile();
        cout<<"Done"<<endl;
      }
      else if(userInput=="6"){
        cout<<"Would you like to save your game before quitting? y/n:"<<endl<<">";
        getline(cin, userInput);
        if(userInput=="y"){
          Ark->toFile();
        }
        else{}
        cout<<"Thanks for playing!"<<endl;
        return 0;
      }
      else if(userInput=="3"){
        Ark->getFood();
      }
      else if(userInput == "4"){
        cout<<"\tYou cast your line into the floodwater..."<<endl;
        Ark->goFish();
      }
      else{
        cout<<"\tInvalid input!"<<endl;
        continue;
      }
    }
  }
  if(didIWin ==1 and isGodHappy==1){
    //win message
    Ark->reset();
    //resets state of ark to let user play again
    cout<<"\tAfter three years, the waters have receded enough that your ark comes to rest on dry land."<<endl;
    cout<<"\tYou and your animal charges have survived the flood!"<<endl;
    cout<<"\tYour Winner"<<endl;
    cout<<"Would you like to play again? y/n"<<endl<<">";
    getline(cin, userInput);
    if(userInput=="y"){
      return 1;
    }
    else{
      cout<<"\tThanks for playing!"<<endl;
      return 0;
      //exit program
    }
  }
  else{
    //triggers if a species goes extinct
    Ark->reset();
    //let user choose if they want to try again after losing
    cout<<"\tWould you like to play again? y/n"<<endl<<">";
    getline(cin, userInput);
    if(userInput=="y"){
      return 1;
    }
    else{
      cout<<"\tThanks for playing!"<<endl;
      return 0;
    }
  }
  return 0;
}






int main(){
  srand(time(0));//seeds random number generator
  ark Ark; //creates ark
  bool continuePlaying=1;//allows for repeated playthroughs in one session
  bool hasPlayedPrev=0;
  do{
    intro(&Ark, hasPlayedPrev);
    continuePlaying=game_loop(&Ark);//returns 1 at end of game if user wants to play again, 0 otherwise
    hasPlayedPrev=1;
  }while(continuePlaying==1);
  return 0;
}
