/*!*********************************************************************************************************************
@file user_app1.c                                                                
@brief User's tasks / applications are written here.  This description
should be replaced by something specific to the task.

----------------------------------------------------------------------------------------------------------------------
To start a new task using this user_app1 as a template:
 1. Copy both user_app1.c and user_app1.h to the Application directory
 2. Rename the files yournewtaskname.c and yournewtaskname.h
 3. Add yournewtaskname.c and yournewtaskname.h to the Application Include and Source groups in the IAR project
 4. Use ctrl-h (make sure "Match Case" is checked) to find and replace all instances of "user_app1" with "yournewtaskname"
 5. Use ctrl-h to find and replace all instances of "UserApp1" with "YourNewTaskName"
 6. Use ctrl-h to find and replace all instances of "USER_APP1" with "YOUR_NEW_TASK_NAME"
 7. Add a call to YourNewTaskNameInitialize() in the init section of main
 8. Add a call to YourNewTaskNameRunActiveState() in the Super Loop section of main
 9. Update yournewtaskname.h per the instructions at the top of yournewtaskname.h
10. Delete this text (between the dashed lines) and update the Description below to describe your task
----------------------------------------------------------------------------------------------------------------------

------------------------------------------------------------------------------------------------------------------------
GLOBALS
- NONE

CONSTANTS
- NONE

TYPES
- NONE

PUBLIC FUNCTIONS
- NONE

PROTECTED FUNCTIONS
- void UserApp1Initialize(void)
- void UserApp1RunActiveState(void)


**********************************************************************************************************************/

#include "configuration.h"

/***********************************************************************************************************************
Global variable definitions with scope across entire project.
All Global variable names shall start with "G_<type>UserApp1"
***********************************************************************************************************************/
/* New variables */
volatile u32 G_u32UserApp1Flags;                          /*!< @brief Global state flags */


/*--------------------------------------------------------------------------------------------------------------------*/
/* Existing variables (defined in other files -- should all contain the "extern" keyword) */
extern volatile u32 G_u32SystemTime1ms;                   /*!< @brief From main.c */
extern volatile u32 G_u32SystemTime1s;                    /*!< @brief From main.c */
extern volatile u32 G_u32SystemFlags;                     /*!< @brief From main.c */
extern volatile u32 G_u32ApplicationFlags;                /*!< @brief From main.c */

extern const u8 aau8Frame[U8_LCD_IMAGE_ROW_SIZE_25PX][U8_LCD_IMAGE_COL_BYTES_25PX];
extern const u8 SmallFont13[U8_LCD_SMALL_FONT_ROWS][U8_LCD_SMALL_FONT_COLUMN_BYTES];
extern const u8 SmallFont15[U8_LCD_SMALL_FONT_ROWS][U8_LCD_SMALL_FONT_COLUMN_BYTES];
extern const u8 SmallFont11[U8_LCD_SMALL_FONT_ROWS][U8_LCD_SMALL_FONT_COLUMN_BYTES];
extern const u8 SmallFont12[U8_LCD_SMALL_FONT_ROWS][U8_LCD_SMALL_FONT_COLUMN_BYTES];
extern const u8 SmallFont10[U8_LCD_SMALL_FONT_ROWS][U8_LCD_SMALL_FONT_COLUMN_BYTES];

/***********************************************************************************************************************
Global variable definitions with scope limited to this local application.
Variable names shall start with "UserApp1_<type>" and be declared as static.
***********************************************************************************************************************/
static fnCode_type UserApp1_pfStateMachine;               /*!< @brief The state machine function pointer */
//static u32 UserApp1_u32Timeout;                           /*!< @brief Timeout counter used across states */


static PixelBlockType ball_score_img;
static PixelAddressType ball_score_str;
static PixelAddressType frame_score_str;
static PixelAddressType confirm_score;
static PixelBlockType clear;
static u16 prv_score = 0;
static u8 all_balls[10][3] = {0};
static u16 frame_scores[10] = {0};
const char *scores[] = {"-", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "15"};
const u8 temp_scores[] = {0, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 15};
// Create a lookup table mapping scores to font bitmaps
const u8 *score_map[] = {SmallFont10[0], SmallFont11[0], SmallFont12[0], SmallFont13[0], SmallFont15[0]};

/**********************************************************************************************************************
Function Definitions
**********************************************************************************************************************/

/*--------------------------------------------------------------------------------------------------------------------*/
/*! @publicsection */                                                                                            
/*--------------------------------------------------------------------------------------------------------------------*/

/*--------------------------------------------------------------------------------------------------------------------*/
/*! @protectedsection */                                                                                            
/*--------------------------------------------------------------------------------------------------------------------*/

/*!--------------------------------------------------------------------------------------------------------------------
@fn void UserApp1Initialize(void)

@brief
Initializes the State Machine and its variables.

Should only be called once in main init section.

Requires:
- NONE

Promises:
- NONE

*/
void UserApp1Initialize(void)
{
  LcdClearScreen();
  PixelBlockType FrameImage;
  FrameImage.u16RowStart = 7;
  FrameImage.u16ColumnStart = 0;
  FrameImage.u16RowSize = 25;
  FrameImage.u16ColumnSize = 25;

  for (uint8_t i = 0; i < 105; i += 21) {
    FrameImage.u16ColumnStart = i;
    LcdLoadBitmap(&aau8Frame[0][0], &FrameImage);
  }

  FrameImage.u16RowStart = 39;
  for (uint8_t i = 0; i < 105; i += 21) {
    FrameImage.u16ColumnStart = i;
    LcdLoadBitmap(&aau8Frame[0][0], &FrameImage);
  }

  const char *Frames1_5[] = {"1", "2", "3", "4", "5"};

  for (uint8_t i = 0, j = 8; i < 5; i++, j += 21) {
    PixelAddressType TopFrames = {U8_LCD_SMALL_FONT_LINE0, j};
    LcdLoadString(Frames1_5[i], LCD_FONT_SMALL, &TopFrames);
}

const char *Frames5_10[] = {"6", "7", "8", "9", "10"};  

for (uint8_t i = 0, j = 8; i < 5; i++, j += 21) {
  PixelAddressType TopFrames = {U8_LCD_SMALL_FONT_LINE4, j};
  LcdLoadString(Frames5_10[i], LCD_FONT_SMALL, &TopFrames);
}

ball_score_img.u16RowStart = U8_LCD_SMALL_FONT_LINE1;
ball_score_img.u16ColumnStart = 2;
ball_score_img.u16RowSize = U8_LCD_SMALL_FONT_ROWS;
ball_score_img.u16ColumnSize = U8_LCD_SMALL_FONT_COLUMNS;

ball_score_str.u16PixelRowAddress = U8_LCD_SMALL_FONT_LINE1;
ball_score_str.u16PixelColumnAddress = 2;

frame_score_str.u16PixelRowAddress = TOP_FRAMES;
frame_score_str.u16PixelColumnAddress = 3;

confirm_score.u16PixelColumnAddress = 110;
confirm_score.u16PixelRowAddress = U8_LCD_SMALL_FONT_LINE3 + 3;

clear.u16RowStart = U8_LCD_SMALL_FONT_LINE3;
clear.u16ColumnStart = 107;
clear.u16RowSize = 25;
clear.u16ColumnSize = 25;

prv_score = 0;
memset(all_balls, 0, sizeof(all_balls));
memset(frame_scores, 0, sizeof(frame_scores));


  /* If good initialization, set state to Idle */
  if( 1 )
  {
    UserApp1_pfStateMachine = UserApp1SM_Idle;
  }
  else
  {
    /* The task isn't properly initialized, so shut it down and don't run */
    UserApp1_pfStateMachine = UserApp1SM_Error;
  }

} /* end UserApp1Initialize() */

  
/*!----------------------------------------------------------------------------------------------------------------------
@fn void UserApp1RunActiveState(void)

@brief Selects and runs one iteration of the current state in the state machine.

All state machines have a TOTAL of 1ms to execute, so on average n state machines
may take 1ms / n to execute.

Requires:
- State machine function pointer points at current state

Promises:
- Calls the function to pointed by the state machine function pointer

*/
void UserApp1RunActiveState(void)
{
  UserApp1_pfStateMachine();

} /* end UserApp1RunActiveState */


/*------------------------------------------------------------------------------------------------------------------*/
/*! @privatesection */                                                                                            
/*--------------------------------------------------------------------------------------------------------------------*/
void DisplayBall(u8 ball_score, const u8 **map, const char **points) {
  if (ball_score >= 10 && ball_score < 15) {
    const u8 *score_bitmap = map[ball_score - 10];  
    LcdLoadBitmap(score_bitmap, &ball_score_img);
  } 
  
  else if (ball_score == 15) {
    const u8 *score_bitmap = map[4];
    LcdLoadBitmap(score_bitmap, &ball_score_img);
  }
  
  else if (ball_score == 0) {
    LcdLoadString(points[ball_score], LCD_FONT_SMALL, &ball_score_str);
  }

  else {
    LcdLoadString(points[ball_score - 1], LCD_FONT_SMALL, &ball_score_str);
  }
}

void DisplayFrameScore(u16 f_score) {
  if (f_score - prv_score != 0) {
    u8 ascii_no[4];
    NumberToAscii(f_score, ascii_no);
    LcdLoadString(ascii_no, LCD_FONT_SMALL, &frame_score_str);
  }
}

void SpareStrikeLogic(u8 f, u8 ball) {
  // Spare logic
  if (((all_balls[f - 1][0] + all_balls[f - 1][1]) == 15) && ball == 0 && all_balls[f - 1][0] != 15) {  // Check if previous frame had a spare (15 in 2 balls) and only add the first ball, no strike
    all_balls[f - 1][2] = all_balls[f][ball];
    frame_scores[f - 1] += all_balls[f][ball];   // Add the current ball onto the spare count frame
  }

  // Strike logic

  if ((all_balls[f - 1][0] == 15) && (ball != 2)) {
    if (ball == 0) {
    all_balls[f - 1][1] = all_balls[f][ball];
    }

    else if (ball == 1) {
      all_balls[f - 1][2] = all_balls[f][ball];
    }

    frame_scores[f - 1] += all_balls[f][ball];    
  }

  // Strike logic (double)
  if ((all_balls[f - 2][0] == 15) && (ball == 0) && (all_balls[f - 1][0] == 15)) {  
    all_balls[f - 2][2] = all_balls[f][ball];
    frame_scores[f - 2] += all_balls[f][ball];
  }
}

/**********************************************************************************************************************
State Machine Function Definitions
**********************************************************************************************************************/
/*-------------------------------------------------------------------------------------------------------------------*/
/* What does this state do? */


// currently a bug where the 10 frame balls don't show or frame score
static void Frame10State(void) {
  static u8 i = 0;
  static u8 ball = 0;
  static u8 frame = 9;
  static u8 counter = 0;

  if (ball == 3) {    // Gameover
      if (WasButtonPressed(BUTTON0)) {
        ButtonAcknowledge(BUTTON0);
        DebugPrintf("Gameover");
        i = 0;
        ball = 0;
        frame = 9;
        counter = 0;
        UserApp1_pfStateMachine = UserApp1Initialize;      
    }
  }

  // Initialize postions for frame score update
  frame_score_str.u16PixelColumnAddress = 3;
  frame_score_str.u16PixelRowAddress = TOP_FRAMES;

  for (counter = 0; counter < 10; counter++) {
    DisplayFrameScore(frame_scores[counter] + prv_score);
    prv_score += frame_scores[counter];
    frame_score_str.u16PixelColumnAddress += 21;

    if (counter == 4) {
      frame_score_str.u16PixelRowAddress = BOTTOM_FRAMES;   // Move onto the bottom set of frames
      frame_score_str.u16PixelColumnAddress = 3;
    }  
  }
  
  prv_score = 0;    // Reset for next frame_score update 


  if (WasButtonPressed(BUTTON1)) {
    ButtonAcknowledge(BUTTON1);
    i++;
    if (i >= sizeof(scores) / sizeof(scores[0])) i = 0;
    DebugPrintf(scores[i]);
    LcdClearPixels(&clear);
    LcdLoadString(scores[i], LCD_FONT_SMALL, &confirm_score);
  }

  if (WasButtonPressed(BUTTON0)) {
    ButtonAcknowledge(BUTTON0);
    all_balls[frame][ball] += temp_scores[i];    // Put in that ball's score

    SpareStrikeLogic(frame, ball);

    switch (ball) {
      case 0:
        if (all_balls[frame][ball] == 15) {
        LcdLoadString("X", LCD_FONT_SMALL, &ball_score_str);
        }

        else {
          DisplayBall(all_balls[frame][ball], score_map, scores);
        }
        break;

      case 1:
        if (all_balls[frame][ball] == 15)
        LcdLoadString("X", LCD_FONT_SMALL, &ball_score_str);

        else if ((all_balls[frame][0] != 15) && (all_balls[frame][0] + all_balls[frame][1] == 15)) {
          LcdLoadString("/", LCD_FONT_SMALL, &ball_score_str);
        }
        
        else {
          DisplayBall(all_balls[frame][ball], score_map, scores);
        }
        break;

      case 2:
        if (all_balls[frame][ball] == 15) {
          LcdLoadString("X", LCD_FONT_SMALL, &ball_score_str);
        }

        else if ((all_balls[frame][1] != 15) && (all_balls[frame][1] + all_balls[frame][2] == 15)) {
          LcdLoadString("/", LCD_FONT_SMALL, &ball_score_str);
        }

        else {
          DisplayBall(all_balls[frame][ball], score_map, scores);
        }
        break;

    }

    frame_scores[frame] += all_balls[frame][ball];
    ball++;
    DebugPrintf("\n");
    DebugPrintNumber(ball);

    ball_score_img.u16ColumnStart += 7;
    ball_score_str.u16PixelColumnAddress += 7;
  }  
}

static void UserApp1SM_Idle(void)
{
  static u8 i = 0;
  static u8 ball_no = 0;
  static u8 frame = 0;
  static u8 balls_sum = 0;
  static bool frame_complete = FALSE;
  static bool frame_adjusted = FALSE;
  static u8 counter;

    // Go to special frame 10 state
    if (frame > 8 && ball_no == 0) {
      i = 0;
      ball_no = 0;
      frame = 0;
      balls_sum = 0;
      frame_complete = FALSE;
      frame_adjusted = FALSE;
      ball_score_img.u16ColumnStart = 86;
      ball_score_str.u16PixelColumnAddress = 86;
      LcdClearPixels(&clear);
      UserApp1_pfStateMachine = Frame10State;
    }

  // Initialize postions for frame score update
  frame_score_str.u16PixelColumnAddress = 3;
  frame_score_str.u16PixelRowAddress = TOP_FRAMES;

  // Constantly update frame scores due to interference from updating ball scores
  // Currently a bug where the 3 ball of frame 1 won't show tell the next ball is thrown in frame 2
  // Best way I could think of doing this right now

  for (counter = 0; counter < 10; counter++) {
    DisplayFrameScore(frame_scores[counter] + prv_score);
    prv_score += frame_scores[counter];
    frame_score_str.u16PixelColumnAddress += 21;

    if (counter == 4) {
      frame_score_str.u16PixelRowAddress = BOTTOM_FRAMES;   // Move onto the bottom set of frames
      frame_score_str.u16PixelColumnAddress = 3;
    }  
  }
  
  prv_score = 0;    // Reset for next frame_score update 

  if (frame == 5 && frame_adjusted == FALSE) {   // Set ball score postions to the bottom set of frames
    ball_score_img.u16RowStart = U8_LCD_SMALL_FONT_LINE5;
    ball_score_img.u16ColumnStart = 2;

    ball_score_str.u16PixelRowAddress = U8_LCD_SMALL_FONT_LINE5;
    ball_score_str.u16PixelColumnAddress = 2;
    frame_adjusted = TRUE;                       // Makes sure the if statement will not keep executing during the 6 frame causing issues
  }


  if (WasButtonPressed(BUTTON1)) {
    ButtonAcknowledge(BUTTON1);
    i++;
    if (i >= sizeof(scores) / sizeof(scores[0])) i = 0;
    DebugPrintf(scores[i]);
    LcdClearPixels(&clear);
    LcdLoadString(scores[i], LCD_FONT_SMALL, &confirm_score);
  }

  if (WasButtonPressed(BUTTON0)) {
    ButtonAcknowledge(BUTTON0);
    all_balls[frame][ball_no] += temp_scores[i];    // Put in that ball's score

    // Check if frame complete with a max score of 15
    balls_sum = 0;
    for (int j = 0; j < 3; j++) {  // Iterate over the 3 ball scores in the frame
      balls_sum += all_balls[frame][j];  // Add each ball score to sum
      if (balls_sum == 15) {
        frame_complete = TRUE;
        break;
      }
    }

    SpareStrikeLogic(frame, ball_no);

    if (frame_complete || ball_no == 2) {
      DebugPrintf("Frame complete");
      switch (ball_no) {
        case 0:
          LcdLoadString("X", LCD_FONT_SMALL, &ball_score_str);
          ball_score_img.u16ColumnStart += 21;
          ball_score_str.u16PixelColumnAddress += 21;
          break;

        case 1:
          LcdLoadString("/", LCD_FONT_SMALL, &ball_score_str);
          ball_score_img.u16ColumnStart += 14;
          ball_score_str.u16PixelColumnAddress += 14;
          break;

        case 2:
          DisplayBall(all_balls[frame][ball_no], score_map, scores);
          ball_score_img.u16ColumnStart += 7;
          ball_score_str.u16PixelColumnAddress += 7;
          break;
      }
      frame_scores[frame] = balls_sum;
      
      // Reset & adjust values
      ball_no = 0;
      frame++;
      frame_complete = FALSE;
    }

    else {    // frame not complete; not all pins knocked down and not ball 3 (index #2)
      DisplayBall(all_balls[frame][ball_no], score_map, scores);
      ball_no++;
      ball_score_img.u16ColumnStart += 7;
      ball_score_str.u16PixelColumnAddress += 7;
    }  
  }   
} /* end UserApp1SM_Idle() */
     

/*-------------------------------------------------------------------------------------------------------------------*/
/* Handle an error */
static void UserApp1SM_Error(void)          
{
  
} /* end UserApp1SM_Error() */




/*--------------------------------------------------------------------------------------------------------------------*/
/* End of File                                                                                                        */
/*--------------------------------------------------------------------------------------------------------------------*/
