


#define CMD_BUF_SIZE 30

extern volatile char cmdBuf[CMD_BUF_SIZE];
extern volatile uint8_t cmdIndex;
extern volatile uint8_t cmdReady;

void ProcessCommandIfReady(void);
void CLI_ParseCommand(char *cmd);
void print_menu(void);
