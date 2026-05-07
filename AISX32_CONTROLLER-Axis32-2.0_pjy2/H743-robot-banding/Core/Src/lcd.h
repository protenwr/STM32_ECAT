

//키보드 정의
#define RT_ALL_COPY	    'a'
#define RT_COPY 		'b'
#define RT_ALL_DELETE	'c'
#define RT_DELETE		'd'
#define RT_LEFT 	    'e'
#define RT_RIGHT	    'f'
#define RT_PGDOWN 	    'g'
#define RT_PGUP 		'h'
#define RT_RENAME  	    'i'
#define RT_FONT 		'j'
#define RT_FILE 	    'k'

#define RT_SPACE 		' '
#define RT_BKSP 		'm'
#define RT_CANCEL 	    'n'
#define RT_ENTER 		'o'
#define RT_ROM_TO_USB	'p'
#define RT_USB_TO_ROM   'q'

//숫자키 정의
#define RT_CLR 		'r'
#define RT_ADD 		't'
#define RT_SUB 		'u'
#define RT_FRB 		'v'
#define RT_ABS 		'w'
#define RT_REL 		'x'




extern void lcd70_get_area(unsigned int x, unsigned int y, unsigned int x1, unsigned int y1);
extern void lcd70_put_area(unsigned int x, unsigned int y, unsigned int x1, unsigned int y1);

extern void LogoDraw(int x, int y);
extern void BMPDraw(int x, int y);
extern void DrawNotRect(int x, int y, int x1, int y1);
extern void DrawLine(int x1, int y1, int x2, int y2, unsigned int  ccolor);
extern void DrawRect(int x, int y, int x1, int y1, unsigned int  ccolor);
extern void DrawFillRect(int x, int y, int x1, int y1, unsigned int ccolor);
extern void ellipseplotpoints(int xcent, int ycent, int x, int y, unsigned int color);
extern void Ellipse(int xcent, int ycent, int rx, int ry, unsigned int ccolor);
extern void ellipseplotpointsFill(int xcent, int ycent, int x, int y, unsigned int color);
extern void EllipseFill(int xcent, int ycent, int rx, int ry, unsigned int color); 

extern void HDrawText12(int Col, int Row , char *ptr, unsigned int ffg, unsigned int bbg);
extern void HDrawText16(int Col, int Row , char *ptr, unsigned int ffg, unsigned int bbg);
extern void HDrawText24(int Col, int Row , char *ptr, unsigned int ffg, unsigned int bbg);

extern int OutPutRead(int sel);
extern void OutPut(int sel, int state);
extern int InPut(int sel);



extern int ColorConv(int dat);
extern void ColorDisp(void);
extern void ColorSetup(void);

extern void KeyDesign(int xx, int yy, int xw, int yw, char *ptr, char *ptr1, unsigned int textcolor, unsigned int outlinecolor, unsigned int bkcolor, unsigned char select, unsigned char font);

extern char Message(char *ptr, char *ptr1, char *ptr2, char *Botton1, char *Botton2, char *Botton3);
extern void RtScreenHead(char *ptr);
//extern void RtNumberKeyDesign(unsigned char no, char sel, int xp, int yp);
//extern char RtNumberKeyArea(int xp, int yp);
//extern double RtNumberDatain(double dat, char cnt, int x, int y, char *ptr, char *ptr1);
//extern void RtFileKeyPanelDesign(unsigned char no,char sel);
//extern char RtFileKeyArea(void);
//extern void RtKeyBoardPanelDesign(unsigned char no,char sel);
//extern char RtKeyBoardArea(void);
//extern void RtKeyBoard(char* dat, int cnt);
//extern void RtIoBoardPanelDesign(unsigned char no,char sel);
//extern char RtIoBoardArea(void);
//extern float RtIoBoard(float dat);
//extern void RtRobotOpPanelDesign(unsigned char no,char sel);
//extern int RtRobotOpAreaPanelArea(void);
//extern void RtFilePanelDesign(unsigned char no,char sel);
//extern char RtFilePanelArea(void);
//extern int RtHorizontalScaleArea(int x, int y, int xw, int yw, short MaxDat, short SetupDat, int Color);
//extern int RtVerticalScaleArea(int x, int y, int xw, int yw, short MaxDat, short SetupDat, int Color);
//extern int RtManualSpeedScrollBar(int dat);

extern void RtFileKeyPanelDesign(unsigned char no,char sel);
extern char RtFileKeyArea(void);

extern void NumberKeyDesign(unsigned char no,char sel,int xp,int yp);
extern char NumberKeyArea(int xp,int yp);
//extern int NumberDatain(int dat, char cnt, int x, int y,char *ptr,char *ptr1,char comma_use);
extern double NumberDatain(double dat, char cnt, int x, int y,char *ptr,char *ptr1, char state);

extern void FileKeyPanelDesign(unsigned char no,char sel);
extern char FileKeyArea(void);

extern void RobotOpPanelDesign(unsigned char no,char sel);
extern int RobotOpAreaPanelArea(void);

extern void RtFilePanelDesign(unsigned char no,char sel);
extern char FilePanelArea(void);

extern int HorizontalScaleArea(int x,int y, int xw, int yw, short MaxDat, short SetupDat,int Color);
extern int VerticalScaleArea(int x,int y, int xw, int yw, short MaxDat, short SetupDat,int Color);
extern int ManualSpeedScrollBar(int dat);
extern int ManualRotateScrollBar(int dat);
//extern int ManualSetupSpeedScrollBar(int dat);
extern int ToolNumberSelect(void);
