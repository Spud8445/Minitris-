#include <AberLED.h>
#include <EEPROM.h>


/*****************************STATE MODEL******************************/

//states
const int S_INVALID = 0;
const int S_START = 1;
const int S_PLAYING = 2;
const int S_END = 3;
const int S_HIGHSCORE = 4;

//defines global variable state to store the current state
//defines stateStartTime to contain the time any state starts
//after being entered
int state = S_INVALID;
unsigned long stateStartTime = 0L;

//function that when called will change the current state
void GoToState(int s)
{
  //sets the state to what is passed into the function
  state = s;
  stateStartTime = millis();
}


//function that will return the time elapsed since the   
//current state was entered
unsigned long GetStateTime()
{
  return millis() - stateStartTime;
}


/*****************************HIGH SCORE STATE******************************/

//variables for the score digits
byte digit1 = 0;//tens digit
byte digit2 = 0;//ones digit

//variables for the high score digits
byte hDigit1 = 0;
byte hDigit2 = 0;

//integer to store the time the player has survived to be used as a score
unsigned long timeSurvived = 0L;

//const integers that store the adresses of EEPROM to be used
const int DIGIT1ADRESS = 0;
const int DIGIT2ADRESS = 1;

//will get the individual digits of the high score from EEPROM
void GetHighScoreDigits()
{
  //reads data from the EEPROM adress DIGIT1ADRESS
  hDigit1 = EEPROM.read(DIGIT1ADRESS);

  //reads data from the EEPROM adress DIGIT2ADRESS
  hDigit2 = EEPROM.read(DIGIT2ADRESS);

  Serial.println(hDigit1);
  Serial.println(hDigit2);
}


//will check the users score against the stored highscore to see if it requires changing
bool NewHighScore()
{
  //if the new score tens digit is greater return true
  if(digit1 > hDigit1)
  {
    return true;
  }
  //if the digits are the same compare the seconds digits
  else if(hDigit1 == digit1)
  {
    if(digit2 > hDigit2)
    {
      return true;
    }
    else
    {
      return false;
    }
  }
  else
  {
    return false;
  }
}


//will write the highscore to EEPROM
void StoreHighScore()
{
  //write digit1 at adress DIGIT1ADRESS
  EEPROM.write(DIGIT1ADRESS, digit1);

  //write digit2 at adress DIGIT2ADRESS
  EEPROM.write(DIGIT2ADRESS, digit2);
}


/*****************************START/END STATES******************************/

//renders the start screen
void RenderStart()
{
  //displays a smiley face in the start state
  AberLED.set(1, 1, GREEN);
  AberLED.set(1, 2, GREEN);
  AberLED.set(2, 1, GREEN);
  AberLED.set(2, 2, GREEN);
  AberLED.set(4, 1, GREEN);
  AberLED.set(5, 1, GREEN);
  AberLED.set(4, 2, GREEN);
  AberLED.set(5, 2, GREEN);
  AberLED.set(0, 4, GREEN);
  AberLED.set(1, 5, GREEN);
  AberLED.set(2, 6, GREEN);
  AberLED.set(3, 6, GREEN);
  AberLED.set(4, 6, GREEN);
  AberLED.set(5, 5, GREEN);
  AberLED.set(6, 4, GREEN);
}


/*renders what was originally the end screen
void RenderEnd()
{
  //displays a sad face 
  AberLED.set(1, 1, RED);
  AberLED.set(1, 2, RED);
  AberLED.set(2, 1, RED);
  AberLED.set(2, 2, RED);
  AberLED.set(4, 1, RED);
  AberLED.set(5, 1, RED);
  AberLED.set(4, 2, RED);
  AberLED.set(5, 2, RED);
  AberLED.set(2, 4, RED);
  AberLED.set(3, 4, RED);
  AberLED.set(4, 4, RED);
  AberLED.set(1, 5, RED);
  AberLED.set(0, 6, RED);
  AberLED.set(5, 5, RED);
  AberLED.set(6, 6, RED);  
}*/


//will get the score as individual digits
void GetScoreDigits()
{
  //convert timeSurvived into seconds
  timeSurvived = timeSurvived / 1000;

  //if the score is only one digit directly allocate it to the ones digit
  if(timeSurvived < 10)
  {
    digit2 = timeSurvived;
    digit1 = 0;
  }
  else
  {
    //converts timeSurvived to a string and gets its length to be
    //used in the char array definition
    String sTimeSurvived = String(timeSurvived);
    int digitNum = sTimeSurvived.length() + 1;

    //char array to store the digits of the score
    char scoreDigits[digitNum];

    //convert timeSurvived into char array, store in scoreDigits
    sTimeSurvived.toCharArray(scoreDigits, digitNum);

    //defines values to be passed into RenderScore using the char array
    digit1 = scoreDigits[0] - '0';
    digit2 = scoreDigits[1] - '0';
  }
}


//will render the users score and high score
void RenderScore(int digit_1, int digit_2)
{ 
  //switch statement for digit_1 with a case for each digit 0 - 9
  switch(digit_1)
  {
    //render 0
    case 0:
      AberLED.set(2, 2, GREEN);
      AberLED.set(1, 2, GREEN);
      AberLED.set(0, 2, GREEN);
      AberLED.set(0, 3, GREEN);
      AberLED.set(0, 4, GREEN);
      AberLED.set(0, 5, GREEN);
      AberLED.set(0, 6, GREEN);
      AberLED.set(1, 6, GREEN);
      AberLED.set(2, 6, GREEN);
      AberLED.set(2, 2, GREEN);
      AberLED.set(2, 3, GREEN);
      AberLED.set(2, 4, GREEN);
      AberLED.set(2, 5, GREEN);
      break;


    //render 1
    case 1:
      for(int y = 2; y < 7; y++)
      {
        AberLED.set(1, y, GREEN);
      }
      break;
        
    //render 2
    case 2:
      AberLED.set(0, 2, GREEN);
      AberLED.set(1, 2, GREEN);
      AberLED.set(2, 2, GREEN);
      AberLED.set(2, 3, GREEN);
      AberLED.set(2, 4, GREEN);
      AberLED.set(1, 4, GREEN);
      AberLED.set(0, 4, GREEN);
      AberLED.set(0, 5, GREEN);
      AberLED.set(0, 6, GREEN);
      AberLED.set(1, 6, GREEN);
      AberLED.set(2, 6, GREEN);
      break;

    //render 3
    case 3:
      AberLED.set(0, 2, GREEN);
      AberLED.set(1, 2, GREEN);
      AberLED.set(2, 2, GREEN);
      AberLED.set(2, 3, GREEN);
      AberLED.set(2, 4, GREEN);
      AberLED.set(2, 5, GREEN);
      AberLED.set(2, 6, GREEN);
      AberLED.set(1, 6, GREEN);
      AberLED.set(0, 6, GREEN);
      AberLED.set(1, 4, GREEN);
      break;

    //render 4
    case 4:
      AberLED.set(2, 2, GREEN);
      AberLED.set(2, 3, GREEN);
      AberLED.set(2, 4, GREEN);
      AberLED.set(2, 5, GREEN);
      AberLED.set(2, 6, GREEN);
      AberLED.set(0, 2, GREEN);
      AberLED.set(0, 3, GREEN);
      AberLED.set(0, 4, GREEN);
      AberLED.set(1, 4, GREEN);
      AberLED.set(2, 4, GREEN);
      AberLED.set(3, 4, GREEN);
      break;

    //render 5
    case 5:
      AberLED.set(0, 2, GREEN);
      AberLED.set(1, 2, GREEN);
      AberLED.set(2, 2, GREEN);
      AberLED.set(0, 3, GREEN);
      AberLED.set(0, 4, GREEN);
      AberLED.set(1, 4, GREEN);
      AberLED.set(2, 4, GREEN);
      AberLED.set(2, 5, GREEN);
      AberLED.set(0, 6, GREEN);
      AberLED.set(2, 6, GREEN);
      AberLED.set(1, 6, GREEN);
      break;

    //render 6
    case 6:
      AberLED.set(2, 2, GREEN);
      AberLED.set(1, 2, GREEN);
      AberLED.set(0, 2, GREEN);
      AberLED.set(0, 3, GREEN);
      AberLED.set(0, 4, GREEN);
      AberLED.set(0, 5, GREEN);
      AberLED.set(0, 6, GREEN);
      AberLED.set(1, 6, GREEN);
      AberLED.set(2, 4, GREEN);
      AberLED.set(2, 6, GREEN);
      AberLED.set(1, 4, GREEN);
      AberLED.set(2, 5, GREEN);
      break;

    //render 7
    case 7:
      AberLED.set(2, 2, GREEN);
      AberLED.set(1, 2, GREEN);
      AberLED.set(0, 2, GREEN);
      AberLED.set(2, 3, GREEN);
      AberLED.set(1, 4, GREEN);
      AberLED.set(0, 5, GREEN);
      break;

    //render 8
    case 8:
      AberLED.set(2, 2, GREEN);
      AberLED.set(1, 2, GREEN);
      AberLED.set(0, 2, GREEN);
      AberLED.set(0, 3, GREEN);
      AberLED.set(0, 4, GREEN);
      AberLED.set(0, 5, GREEN);
      AberLED.set(0, 6, GREEN);
      AberLED.set(1, 6, GREEN);
      AberLED.set(1, 4, GREEN);
      AberLED.set(2, 6, GREEN);
      AberLED.set(2, 2, GREEN);
      AberLED.set(2, 3, GREEN);
      AberLED.set(2, 4, GREEN);
      AberLED.set(2, 5, GREEN);
      break;

    //render 9
    case 9:
      AberLED.set(0, 2, GREEN);
      AberLED.set(0, 3, GREEN);
      AberLED.set(0, 4, GREEN);
      AberLED.set(1, 4, GREEN);
      AberLED.set(2, 2, GREEN);
      AberLED.set(2, 4, GREEN);
      AberLED.set(1, 2, GREEN);
      AberLED.set(2, 5, GREEN);
      AberLED.set(2, 3, GREEN);
      AberLED.set(2, 6, GREEN);
      break;
  }
  //switch statement for digit_2 with a case for each digit 0 - 9
   switch(digit_2)
  {
    //render 0
    case 0:
      AberLED.set(6, 2, GREEN);
      AberLED.set(5, 2, GREEN);
      AberLED.set(4, 2, GREEN);
      AberLED.set(4, 3, GREEN);
      AberLED.set(4, 4, GREEN);
      AberLED.set(4, 5, GREEN);
      AberLED.set(4, 6, GREEN);
      AberLED.set(5, 6, GREEN);
      AberLED.set(6, 6, GREEN);
      AberLED.set(6, 2, GREEN);
      AberLED.set(6, 3, GREEN);
      AberLED.set(6, 4, GREEN);
      AberLED.set(6, 5, GREEN);
      break;

    //render 1
    case 1:
      for(int y = 2; y < 7; y++)
      {
        AberLED.set(5, y, GREEN);
      }
      break;

    //render 2
    case 2:
      AberLED.set(4, 2, GREEN);
      AberLED.set(5, 2, GREEN);
      AberLED.set(6, 2, GREEN);
      AberLED.set(6, 3, GREEN);
      AberLED.set(6, 4, GREEN);
      AberLED.set(5, 4, GREEN);
      AberLED.set(4, 4, GREEN);
      AberLED.set(4, 5, GREEN);
      AberLED.set(4, 6, GREEN);
      AberLED.set(5, 6, GREEN);
      AberLED.set(6, 6, GREEN);
      break;

    //render 3
    case 3:
      AberLED.set(4, 2, GREEN);
      AberLED.set(5, 2, GREEN);
      AberLED.set(6, 2, GREEN);
      AberLED.set(6, 3, GREEN);
      AberLED.set(6, 4, GREEN);
      AberLED.set(6, 5, GREEN);
      AberLED.set(6, 6, GREEN);
      AberLED.set(5, 6, GREEN);
      AberLED.set(4, 6, GREEN);
      AberLED.set(5, 4, GREEN);
      break;

    //render 4
    case 4:
      AberLED.set(6, 2, GREEN);
      AberLED.set(6, 3, GREEN);
      AberLED.set(6, 4, GREEN);
      AberLED.set(6, 5, GREEN);
      AberLED.set(6, 6, GREEN);
      AberLED.set(4, 2, GREEN);
      AberLED.set(4, 3, GREEN);
      AberLED.set(4, 4, GREEN);
      AberLED.set(5, 4, GREEN);
      AberLED.set(6, 5, GREEN);
      AberLED.set(7, 4, GREEN);
      break;

    //render 5
    case 5:
      AberLED.set(4, 2, GREEN);
      AberLED.set(5, 2, GREEN);
      AberLED.set(6, 2, GREEN);
      AberLED.set(4, 3, GREEN);
      AberLED.set(4, 4, GREEN);
      AberLED.set(5, 4, GREEN);
      AberLED.set(6, 4, GREEN);
      AberLED.set(6, 5, GREEN);
      AberLED.set(4, 6, GREEN);
      AberLED.set(6, 6, GREEN);
      AberLED.set(5, 6, GREEN);
      break;

    //render 6
    case 6:
      AberLED.set(6, 2, GREEN);
      AberLED.set(5, 2, GREEN);
      AberLED.set(4, 2, GREEN);
      AberLED.set(4, 3, GREEN);
      AberLED.set(4, 4, GREEN);
      AberLED.set(4, 5, GREEN);
      AberLED.set(4, 6, GREEN);
      AberLED.set(5, 6, GREEN);
      AberLED.set(6, 4, GREEN);
      AberLED.set(6, 6, GREEN);
      AberLED.set(5, 4, GREEN);
      AberLED.set(6, 5, GREEN);
      break;

    //render 7
    case 7:
      AberLED.set(6, 2, GREEN);
      AberLED.set(5, 2, GREEN);
      AberLED.set(7, 2, GREEN);
      AberLED.set(7, 3, GREEN);
      AberLED.set(6, 4, GREEN);
      AberLED.set(5, 5, GREEN);
      break;

    //render 8
    case 8:
      AberLED.set(6, 2, GREEN);
      AberLED.set(5, 2, GREEN);
      AberLED.set(4, 2, GREEN);
      AberLED.set(4, 3, GREEN);
      AberLED.set(4, 4, GREEN);
      AberLED.set(4, 5, GREEN);
      AberLED.set(4, 6, GREEN);
      AberLED.set(5, 6, GREEN);
      AberLED.set(5, 4, GREEN);
      AberLED.set(6, 6, GREEN);
      AberLED.set(6, 2, GREEN);
      AberLED.set(6, 3, GREEN);
      AberLED.set(6, 4, GREEN);
      AberLED.set(6, 5, GREEN);
      break;

    //render 9
    case 9:
      AberLED.set(4, 2, GREEN);
      AberLED.set(4, 3, GREEN);
      AberLED.set(4, 4, GREEN);
      AberLED.set(5, 4, GREEN);
      AberLED.set(6, 2, GREEN);
      AberLED.set(6, 4, GREEN);
      AberLED.set(5, 2, GREEN);
      AberLED.set(6, 5, GREEN);
      AberLED.set(6, 3, GREEN);
      AberLED.set(6, 6, GREEN);
      break;
  }
}


/*****************************PLAYER MODEL******************************/

//assigns variables to be used for the falling block timer
unsigned long playerFallTimer = 0L;
int PLAYERFALLINTERVAL = 150;

//bool for if the players block has hit a red block or the ground
bool playerBlockLanded = false;

//inits variables to store the player block cordinates
int playerBlock1XCord;
int playerBlock1YCord = 0;
int playerBlock2XCord;
int playerBlock2YCord = 0;


//will create a new player block at a random x position
void CreateNewPlayerBlock()
{
  //assigns random x position to block1
  playerBlock1XCord = random(8);

  //50/50 random, the block2 spawns to either the right or the left of block1
  int block2Pos = random(2);

  //if block2Pos is 0 block2 spawns to the left of block1 unless block 1 is at x =  0
  if(block2Pos == 0)
  {
    if(playerBlock1XCord != 0)
    {
      playerBlock2XCord = playerBlock1XCord - 1;
    }
    //else block2 spawns on the right
    else
    {
      playerBlock2XCord = playerBlock1XCord + 1;
    }
  }

  //if block2Pos is 1 then block2 spawns to the right of block1 unless block 1 is at x = 7
  if(block2Pos == 1)
  {
    if(playerBlock1XCord != 7)
    {
      playerBlock2XCord = playerBlock1XCord + 1;
    }
    //else block2 spawns on the left
    else
    {
      playerBlock2XCord = playerBlock1XCord - 1;
    }
  }

  //reset y coordinates
  playerBlock1YCord = 0;
  playerBlock2YCord = 0;

  //reset playerVlockLanded
  playerBlockLanded = false;
}


//will make the players block fall
void PlayerBlockFall()
{
  if(playerBlock1YCord < 7 && playerBlock2YCord < 7)
  {
    playerBlock1YCord++;
    playerBlock2YCord++;
  } 
}


//will change the cordinates of the player block so that it moves left
void MovePlayerLeft()
{
  //if the x cordinate is within the screens boundaries decrement the
  //x cordinate
  if(playerBlock1XCord > 0 && playerBlock2XCord > 0)
  {
    playerBlock1XCord--;
    playerBlock2XCord--;
  }
}


//will change the cordinates of the player block so that it moves right
void MovePlayerRight()
{
  //if the x cordinate is within the screens boundaries increment the
  //x cordinate
  if(playerBlock1XCord < 7 && playerBlock2XCord < 7)
  {
    playerBlock1XCord++;
    playerBlock2XCord++;
  }
}


//will move block 2 around block 1 clockwise(spin the blocks)
void MovePlayerClockwise()
{
  //12 -> 3
  if(playerBlock2YCord == playerBlock1YCord - 1 && playerBlock1XCord != 7 )
  {
    //only if block1 x coordinate is not 7 to preserve boundries of the display
    //equate y coordinates and block2 x coordinate is block1 + 1 to move block 2 to the right of block 1
    playerBlock2YCord = playerBlock1YCord;
    playerBlock2XCord = playerBlock1XCord + 1;
  }

  //3 -> 6
  else if(playerBlock2XCord == playerBlock1XCord + 1)
  {
    //equate x coordinates and block2 y coordinate is block1 y + 1 to move block 2 beneath block 1
    playerBlock2XCord = playerBlock1XCord;
    playerBlock2YCord = playerBlock1YCord + 1;
  }

  //6 -> 9
  else if(playerBlock2YCord == playerBlock1YCord + 1 && playerBlock1XCord != 0)
  {
    //only if block1 x coordinate is not 0 to preserve boundries of the display
    //equate y coordinates and block2 x coordinate = block1 x - 1 to move block2 to the left of block1
    playerBlock2YCord = playerBlock1YCord;
    playerBlock2XCord = playerBlock1XCord - 1;
  }

  //9 -> 12
  else if(playerBlock2XCord == playerBlock1XCord - 1 && playerBlock1YCord != 0)
  {
    //only if block1 y coordinate is not 0 to preserve boundries of the display
    //equate x coordinates and block2 y coordinate = block1 y  - 1 to move block2 above block1
    playerBlock2YCord = playerBlock1YCord - 1;
    playerBlock2XCord = playerBlock1XCord;
  }
}


//will move the block 2 anti-clockwise around block 1(spin the blocks)
void MovePlayerAntiClockwise()
{
  //12 -> 9
  if(playerBlock2YCord == playerBlock1YCord - 1 && playerBlock1XCord != 0)
  {
    //only if block1 x coordinate is not 0 to preserve boundries of the display
    //equate y coordinates and block2 x = block1 x - 1 to move block2 to the left of block1
    playerBlock2YCord = playerBlock1YCord;
    playerBlock2XCord = playerBlock1XCord - 1;
  }

  //9 -> 6
  else if(playerBlock2XCord == playerBlock1XCord - 1)
  {
    //equate x coordinates and block2 y = block1 y + 1 so that block2 moves beneath block1
    playerBlock2XCord = playerBlock1XCord;
    playerBlock2YCord = playerBlock1YCord + 1;
  }

  //6 -> 3
  else if(playerBlock2YCord == playerBlock1YCord + 1 && playerBlock1XCord != 7)
  {
    //only if block1 x coordinate is not 7 to preserve boundries of the display
    //equate y coordinates and block2 x = block1 x + 1 to move block2 to the right of block1
    playerBlock2YCord = playerBlock1YCord;
    playerBlock2XCord = playerBlock1XCord + 1 ;
  }

  //3 -> 12
  else if(playerBlock2XCord == playerBlock1XCord + 1 && playerBlock1YCord != 0)
  {
    //only if block1 y coordinate is not 0 to preserve boundries of the display
    //equate x coordinates and block2 y = block1 y - 1 so that block2 moves above block1
    playerBlock2XCord = playerBlock1XCord;
    playerBlock2YCord = playerBlock1YCord - 1;
  }
}


//will render the players block
void RenderPlayerBlock()
{
  AberLED.set(playerBlock1XCord, playerBlock1YCord, YELLOW);
  AberLED.set(playerBlock2XCord, playerBlock2YCord, YELLOW);
}


/*****************************GENERAL GAME MODEL******************************/

//creates a 2d array to represent the game screen
//void or 0 - empty space
//1 - red block
//2 - primed space(a space that will stop the players yellow block creating a red block)
int gameGrid[8][8];


//will "prime" a pace determined by the x,y coordinates passed in
void PrimeSpace(int x, int y)
{
  //if statement to prevent wrap around
  if(y >= 0)
  {
    gameGrid[x][y] = 2;  
  }   
}


//resets the game model array gameGrid
void ResetGameModel()
{
  //itterates all the way through gameGrid setting every value to 0 which
  //represents an empty space so the game will be clear of all blocks
  for(int x = 0; x < 8; x++)
  { 
    for(int y = 0; y < 8 ; y++)
    {
      gameGrid[x][y] = 0;
    }
  }
}


//will update the players block location to be red in the game model 
//for after the players block lands
void UpdateGameModel()
{
  //the player block current position is set to "red" in the game model
  gameGrid[playerBlock1XCord][playerBlock1YCord] = 1;
  gameGrid[playerBlock2XCord][playerBlock2YCord] = 1;

  //primes the space above the newly created red block for block1 as long as there is no red block above it, for example the two blocks land
  //in a vertical state
  if(gameGrid[playerBlock1XCord][playerBlock1YCord - 1] != 1)
  {
    PrimeSpace(playerBlock1XCord, playerBlock1YCord - 1);
  } 

  //primes the space above the newly created red block for block2 as long as there is no red block above it, for example the two blocks land
  //in a vertical state
  if(gameGrid[playerBlock2XCord][playerBlock2YCord - 1] != 1)
  {
    PrimeSpace(playerBlock2XCord, playerBlock2YCord - 1);
  } 
}


//will scroll all the blocks/rows on the screen down by one place
void ScrollRowsAbove(int y)
{
  y--;
  for(; y  >= 0; y--)
  {
    for(int x = 0; x < 8; x++)
    {
      //stores what is in the current space to the space below
      //by setting the next 'y space' to the previous
      gameGrid[x][y + 1] = gameGrid[x][y];
    }
  }

  //empty the top row
  for(int i = 0; i < 8; i++)
  {
    gameGrid[i][0] = 0;
  }
    
  //re init primed spaces on the top row if needed
  for(int j = 0; j < 8; j++)
  {
    if(gameGrid[j][1] == 1)
    {
      PrimeSpace(j, 0);
    }
  }
}


//will check to see if ScrollAllDown call is needed
void ScrollCheck()
{
  //code to check for scroll
  //variable to store the number of red blocks found in a given row
  int blockCounter = 0;

  for(int y = 0; y < 8; y++)
  {
    for(int x = 0; x < 8; x++)
    {
      //if a red block is present at the coordinate increment blockCounter
        if(gameGrid[x][y] == 1)
          {
            blockCounter++;
          }
    }
    //if blockCounter = 8 then the row is 'full' so call Scroll
    
    if(blockCounter == 8)
    {
      ScrollRowsAbove(y);
      //reset block counter
      blockCounter = 0;
    }
    //otherwise just reset the counter
    else
    {
      //reset block counter
      blockCounter = 0;
    }
  }
}


//will check to see if the players block has landed
void HasBlockLanded()
{
  //if the players block is at the coordinates of a "primed" space then
  //playerBlockLanded becomes true
  if(gameGrid[playerBlock1XCord][playerBlock1YCord] == 2 || gameGrid[playerBlock2XCord][playerBlock2YCord])
  {
    playerBlockLanded = true;
  }
}


//will render the red blocks using the 2d array
void RenderBlocks()
{
  //iterates through the 2d array and for every "1" in the array a red block
  //is rendered
  for(int x = 0; x < 8; x++)
  { 
    for(int y = 0; y < 8 ; y++)
    {
      if(gameGrid[x][y] == 1)
      {
        AberLED.set(x, y, RED);
      }
    }
  }
}


//will check to see if the game has ended and return a boolean
bool GameEnded()
{
  //if a player block is created at a space where a red block already exists then
  //then GameEnded is true
  if(gameGrid[playerBlock1XCord][playerBlock1YCord] == 1 || gameGrid[playerBlock2XCord][playerBlock2YCord] == 1 && playerBlock1YCord == 0 && playerBlock2YCord == 0)
  {
    return true;
  }
  else
  {
    return false;
  }
}


/*****************************MAIN PROGRAM******************************/

//function that will handle all inputs from the user
void HandleInput()
{
  //switch statement with a case for each state
  switch (state)
  {
    case S_START:
      //changes state to PLAYING if the FIRE button is 
      //pressed in the START state
      if(AberLED.getButtonDown(FIRE))
      {
        GoToState(S_PLAYING);
      }
      break;
    
    case S_PLAYING:
      //if LEFT button is pressed and the space to the player blocks left 
      //is not containing a red block  move the players block left by calling MovePlayerLeft
      if(AberLED.getButtonDown(LEFT))
      {
        if(gameGrid[playerBlock1XCord - 1][playerBlock1YCord] != 1)
        {
          MovePlayerLeft();
        }
      }

     //if RIGHT button is pressed and the space to the player blocks right  
     //is not containing a red block move the players block left by calling MovePlayerLeft
      if(AberLED.getButtonDown(RIGHT))
      {
        if(gameGrid[playerBlock1XCord + 1][playerBlock1YCord] != 1)
        {
          MovePlayerRight();
        }
      }

      //if DOWN is pressed the blocks are moved clockwise
      if(AberLED.getButtonDown(DOWN))
      {
        MovePlayerClockwise();
      } 

      //if UP is pressed move the blocks anti-clockwise
      if(AberLED.getButtonDown(UP))
      {
        MovePlayerAntiClockwise();
      }
      break;
    
    //changes the state to START if the FIRE button is pressed
    //and 1 second has elapsed in the END state
    case S_END:
      if(AberLED.getButtonDown(FIRE) && GetStateTime() >= 1000)
      {
        GoToState(S_HIGHSCORE);
      }
      break;

    case S_HIGHSCORE:
      if(AberLED.getButtonDown(FIRE))
      {
        GoToState(S_START);
      }
      break;

    default: 
      Serial.println("Invalid state");
      break;
  }
}


//function that will update the game model
void UpdateModel()
{
  //switch statement with a case for each state
  switch (state)
  {
    case S_START:
      //re init score digits
      digit1 = 0;
      digit2 = 0;

      //re init block fall timer 
      PLAYERFALLINTERVAL = 150;
      playerFallTimer = PLAYERFALLINTERVAL;

      //resets the game model array each time the start state is entered
      //this means the game can be replayed without re-compiling
      ResetGameModel();

      //primes the bottom row
      for(int x = 0; x < 8; x++)
      {
        PrimeSpace(x, 7);
      }

      //creates the first player block
      CreateNewPlayerBlock();
      break;
    
    case S_PLAYING:

      HasBlockLanded();

      //if the block has landed then the game model is updated, a function to see if a scroll down is needed is called,
      //a new player block is created and a function to see if the game has ended is called
      if(playerBlockLanded)
      {
        UpdateGameModel();
        ScrollCheck();
        CreateNewPlayerBlock();  
        GameEnded();    
      } 

      //player block will fall every PLAYERFALLINTERVAL ms after the start 
      //of the playing state
      if(GetStateTime() >= playerFallTimer)
      {
        //increment timer
        playerFallTimer = PLAYERFALLINTERVAL + GetStateTime();
        PlayerBlockFall();
      }


      //if the game has ended then go to the end state
      if(GameEnded())
      {
        timeSurvived = GetStateTime();
        GetScoreDigits();
        GoToState(S_END);
      }
      break;
    
    case S_END:
      GetHighScoreDigits();
      NewHighScore();
      if(NewHighScore() == true)
      {
        StoreHighScore();
      }
      break;

    case S_HIGHSCORE:
      break;
    
    default: 
      Serial.println("Invalid state");
      break;
  }
}


//function that will render all game graphics
void Render()
{
  //switch statement with a case for each state
  switch (state)
  {
    case S_START:
      AberLED.addToText("Start State");
      RenderStart();
      break;
    
    case S_PLAYING:
      AberLED.addToText("Playing State");
      RenderBlocks();
      RenderPlayerBlock();
      break;
    
    case S_END:
      //RenderEnd();
      AberLED.addToText("End State");
      RenderScore(digit1, digit2);   
      break;

    case S_HIGHSCORE:
    AberLED.addToText("High Score State");
      RenderScore(hDigit1, hDigit2);
      break;
    
    default: 
      Serial.println("Invalid state");
      break;
  }
}


void setup() 
{
  AberLED.begin();
  Serial.begin(9600);
  GoToState(S_START);

  //sets the random seed by reading the variations in
  //voltages on the analogue pins
  int seed = 0;
  for(int i = 0; i < 10; i++)
  {
    seed += analogRead(A4);
    delay(40);//allows for voltage to change
  }
  //sets random seed to the voltage variation stored in seed
  randomSeed(seed);
}


void loop() 
{
  HandleInput();
  UpdateModel();
  AberLED.clear();
  AberLED.clearText();
  Render();
  AberLED.swap();
}
