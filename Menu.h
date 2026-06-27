#include <Arduino.h>
#include <SerialMenuCmd.h>

// ------ menu -------------
SerialMenuCmd CmdLine;

//tMenuCmdTxt txt_DisplayMenu[] = "? - Weergeven menu";
tMenuCmdTxt txt_Status[] = "s - status";
tMenuCmdTxt txt_Id[] = "i - zet sectie id";
tMenuCmdTxt txt_Type[] = "t - zet sectie type";
tMenuCmdTxt txt_RelaisAan[] = "a - zet output aan";
tMenuCmdTxt txt_RelaisUit[] = "u - zet output uit";
tMenuCmdTxt txt_Menu[] = "? - menu";
tMenuCmdTxt txt_Prompt[] = "-";

// callback funties voor menu
void DisplayStatus(void);
void DisplayMenu(void);
void SetId(void);
void SetType(void);
void SetOutputAan(void);
void SetOutputUit(void);

void SetRelais(uint8_t aState);

// menu structure
stMenuCmd list[] = {
  { txt_Status, 's', DisplayStatus },
  { txt_Id, 'i', SetId },
  { txt_Type, 't', SetType },
  { txt_RelaisAan, 'a', SetOutputAan },
  { txt_RelaisUit, 'u', SetOutputUit },
  { txt_Menu, '?', DisplayMenu }
};

//KmenuCount contains the number of CmdLine
#define NbCmds sizeof(list) / sizeof(stMenuCmd)