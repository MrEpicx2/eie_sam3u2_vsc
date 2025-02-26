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

PixelBlockType score;
  score.u16RowStart = U8_LCD_SMALL_FONT_LINE1;
  score.u16ColumnStart = 9;
  score.u16RowSize = U8_LCD_SMALL_FONT_ROWS;
  score.u16ColumnSize = U8_LCD_SMALL_FONT_COLUMNS;
LcdLoadBitmap(&SmallFont15[0][0], &score);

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


/**********************************************************************************************************************
State Machine Function Definitions
**********************************************************************************************************************/
/*-------------------------------------------------------------------------------------------------------------------*/
/* What does this state do? */
static void UserApp1SM_Idle(void)
{
     
} /* end UserApp1SM_Idle() */
     

/*-------------------------------------------------------------------------------------------------------------------*/
/* Handle an error */
static void UserApp1SM_Error(void)          
{
  
} /* end UserApp1SM_Error() */




/*--------------------------------------------------------------------------------------------------------------------*/
/* End of File                                                                                                        */
/*--------------------------------------------------------------------------------------------------------------------*/
