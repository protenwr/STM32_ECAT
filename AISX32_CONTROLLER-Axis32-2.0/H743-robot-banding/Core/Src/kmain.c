

#include <kmain.h>

//unsigned short  TotalSlave; //전체슬레이브수
//unsigned short  ServoMotor; //서보모터수
char EcatInitState; //초기화 상태
unsigned short NowSlaveCount; //현재 연결되어 있는 슬레이브수
int StateReadTime = 10;


//char Language = 0;
//char str[300];
//char sstr[300];
//
//float TOUCH_CLB[6]; //
//unsigned short TouchX,TouchY; //
//int ExcTimeChk[9];
//
////타이머
//int IntDelayCount,MassageIntDelayCount; //타이머로사용 인터럽터 내부에서 카운터함
//int IntToggleCount; //디스플레이 타이머로사용 인터럽터 내부에서 카운터함
//int BelTimer; //0이 아니면 인터럽터에서 뷰져를 울린다?
//
//
//
//
//char *MassPtr0,*MassPtr1,*MassPtr2,*MassPtr3;
//int MpgEncoder;
//unsigned short MpgEncoderBuf1,MpgEncoderBuf2; //16비트 엔코드를 32비트로 변환하기 위한 버퍼
//unsigned short OutPutBuf1,OutPutBuf2,InBuf1,InBuf2,InBuf3; //입출력 버퍼
//unsigned short OutPutBufCopy1,OutPutBufCopy2;
//unsigned short OutPutBuf1Mem, OutPutBuf2Mem,InBuf1Mem, InBuf2Mem, InBuf3Mem;
//
//short WatchDogCount = 0;
//short OldWatchDogCount = 0;
//
//volatile char CommunicationError = 0;  //0.1초동안 통신이 되지 않으면 에러처리를 하기위한 카운터
//
//
//char AxisBufferCount = 0;




















////메모리 할당
//#define STRUCT_SIZE 10240
//
//typedef struct {
//    int value1;
//    unsigned long index;
//    unsigned int buffer[STRUCT_SIZE];
//} MyStruct;
//
//MyStruct myStruct __attribute__((section(".myMemorySection")));






char wifi_ssid[32]; // AP의 SSID
char wifi_password[32];// AP의 비밀번호


char Language = 1;
char str[300];
float TOUCH_CLB[6]; //
unsigned short TouchX,TouchY; //




char InternalFileSave = 0;
int FatTime = 0;
int FileNo = 0;
int RtFilePanelButton;
volatile unsigned short OutPutBuf1,OutPutBuf2,InBuf1,InBuf2,InBuf3,InBuf4,InBuf5; //입출력 버퍼
char TestMode = 0;
//타이머
int IntDelayCount,MassageIntDelayCount; //타이머로사용 인터럽터 내부에서 카운터함
int IntToggleCount; //디스플레이 타이머로사용 인터럽터 내부에서 카운터함
int BelTimer; //0이 아니면 인터럽터에서 뷰져를 울린다?
int CycleTimer;  //자동시에 한싸이클을 체크하기 위해사용


//파일명버퍼
char OpenFileName[60];


//FRB
char EditAreaState[2];
short FrbStartLine[2];
short FrbSelectLine[2];
short FrbAreaTouchStateX[2];
short FrbAreaTouchStateY[2];
short InsideAreaTouchStateX[2];
short InsideAreaTouchStateY[2];



int EStopErrorBuffer=0;   //인터럽터에서 에러가 발생하면 에러 내용을 저장하는 버퍼
int SupplyEStopErrorBuffer=0;   //인터럽터에서 에러가 발생하면 에러 내용을 저장하는 버퍼

//////////////////
char EtherCatInitState = 0;  //이더캣 초기화상태
char *MassPtr0="",*MassPtr1="",*MassPtr2="",*MassPtr3="";

int ServoOnTimer=0;
int ExcTimeChk[10];

char DispState[BENDING_ROBOT_COUNT];
char ButtonDisp;
char IoErrorNumber;
int rrtcnt[2];

volatile char CommunicationError;  //0.1초동안 통신이 되지 않으면 에러처리를 하기위한 카운터

int ParameterRobotSelect = 0;
int ProgramRobotSelect = 0;

char SupplyAutoState;
char SupplyStepFg;
char SupplyStepCnt;
short SupplyTimer;
short SupplyErrorTimer;
char SupplyErrorNo;
char SupplyComplete;

short SupplyAlignmentTimer;

char SupplyHomeStepCnt;
short SupplyHomeTimer;

unsigned short OutPutBuf1M,OutPutBuf2M,InBuf1M,InBuf2M,InBuf3M,InBuf4M,InBuf5M;
char ParameterState = 0;

double ManualStartBendAngle[2][4] = {{0, 0, 0, 0},{0, 0, 0, 0}};
double ManualSpringBack[2][4] = {{4, 4, 4, 4},{10, 10, 10, 10}};
double ManualBendAngle = 90;
double ManualBendRollerRadius[2][4] = {{15.0, 20.0, 20.0, 20.0},{15.0, 20.0, 20.0, 20.0}};
double ManualScale;
double ManualAng45;

float FrbToolRadiusToRadius[2][4];
float FrbBendingAngleToAngle[2][FRB_MAX_LINE]; //FRB밴딩각도에 대한 변경된 밴딩각도
float FrbBendingAngleToArcLen[2][FRB_MAX_LINE]; //FRB밴딩각도에 대한 호기장
float FrbFeedingToFeeding[2][FRB_MAX_LINE]; //FRB피딩에 대한 변경된 피딩
float FrbBendingAngleToSpringBackAngle[2][FRB_MAX_LINE]; //FRB밴딩각도에 대한 스프링백각도
//float FrbBendingAngleToSpringBackFeeding[2][FRB_MAX_LINE]; //FRB밴딩각도에 대한 스프링백피딩
float RunEndPipeLength[2];
//float Data90[2][4] = { {86.4, 85.46, 86.4, 85.46}, {86.4, 85.46, 86.4, 85.46} }; //90도를 밴딩하고 측정한한 결과를 저장   //3단 86.4   4단 85.46

struct MeasurementData MeasurementDat[2];


char MeasurementMode = 0;
char MeasurementBendingCount = 0;
float MeasurementFeed = 0;
float MeasurementRotate = 0;
float MeasurementStartAngle = 0;

char ManualDispStop = 0;

char PipeFreeControl = 0;

char PipeSupply = 0;

//char SupplyMachineControlState = 0;
//char SupplyMachineControlNumber = 0;
//char SupplyMachineControlCwButton = 0;
//char SupplyMachineControlCcwButton = 0;
//char SupplyMachineControlEStopButton = 0;

char MpgScale = 0;
char MpgScaleOld = 0;
char MpgSelect = 0;
char MpgSelectOld = 0;
char PortableMpgState;
char LimitRelease = 0; //리미트해제
//char AutomaticChuckPosition = 0;

char ManualAutoState = 0;
int GateStopTimer = 0;



struct MemoryData MemoryDat;

//파라메타
struct ParameterData ParameterOD;


char AutoRunState=0;
char ErrorMessageDuringOperation[MAX_GROUP_COUNT];  //동작중 에러 메세지
//double BendingSpringScale[MAX_GROUP_COUNT];
char RunNextToolNo[2];
double RunNextRotateAngle[2];
char ChuckPositionNo = 0;
int LineChange[2]; //보조로보트를 밴딩 위치로 이동할때 다음 라인으로 바뀌었는지 판단
int MpgEncoder;
char MpgState = 0;
char RobotSelectState = 0;
int ManualToolNumber = 1;
double ManualSpeed = 0;
double ManualSpeedOld[MAX_GROUP_COUNT];
double ManualRotate = 0;



int StepFg[2];  //스텝버턴 눌린상태 기록
int AutoState[2]; //0==정지 1==자동  2==스텝  3==MPG   4==자동왈료   5==에러



int  DelayTimer[2]; //지연시간 명령일때 사용
char RunState[2];  //0==명령이 실행종료  1==명령이 실행중




double BendToolPointMem[MAX_GROUP_COUNT][3]; //밴딩툴좌표
double BendToolPoint[MAX_GROUP_COUNT][3]; //밴딩툴좌표
double AxisControlData[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];  //축제어 각도데이타
double ControlSpeed[MAX_GROUP_COUNT];    //속도데이타

double RelRotateData[FRB_MAX_LINE];
double SerchWireLength[2];



double ContinuousInterpolationFeeding[MAX_GROUP_COUNT]; //연속보간제어 피딩데이타버퍼
double ContinuousInterpolationAngule[MAX_GROUP_COUNT]; //연속보간제어 회전데이타버퍼
double ContinuousInterpolationData[MAX_GROUP_COUNT][CONTINUOUS_INTERPOLATION_BUFFER_COUNT][10]; //연속보간제어 데이타버퍼
double ContinuousInterpolationStartAngule[MAX_GROUP_COUNT]; //연속보간제어 밴딩헤드각도
double CircleControlData[MAX_GROUP_COUNT][9];  //회전동작용


double RobotCoordinateMoveData[MAX_GROUP_COUNT][3]; //로보트 좌표 이송 데이타
double RobotCoordinateAngleData[MAX_GROUP_COUNT][3]; //로보트 좌표 회전 데이타

int ControlState[MAX_GROUP_COUNT];  //제어방법
char OpControlState[MAX_GROUP_COUNT];


char RobotABSync; //로보트 AB 동시동작  //피딩과 회전만 동시동작 가능
char RobotOrToolCoordinateControl[MAX_GROUP_COUNT]; //로보트좌표


double BendToolAngule[MAX_GROUP_COUNT][3];  // 각도xyz




double xyz[XYZR_MAX_DATA][6];
double m_EndRotateAngule[2]; //끝단각도
double m_EndPipeLength[2];

char RotationFollowStatusWhenBanding[MAX_GROUP_COUNT]; //CMD_BENDF, CMD_BENDF명령에서사용 밴딩시 회전따라가기 상태


int FrbLastLine = 0;



struct RtOpenData RtOD;
//struct RtOpenData RtOD_Back;


// 복사 붙여넣기용 버퍼
char CopyFrbBreakState;
char CopyFrbCommand[4];
float CopyFrbFeedSpeed;
float CopyFrbFeedData;
float CopyFrbRotateSpeed;
float CopyFrbRotateData;
float CopyFrbBendSpeed;
float CopyFrbBendData;
float CopyFrbBendingCorrection;
float CopyFrbRotateCorrection;
float CopyFrbFeedingCorrection;
float CopyFrbPipeRadius;

char CopyFrbInSideRobotSelect[10];
int CopyFrbInSideCommand[10];
float CopyFrbInSideSpeed[10];
float CopyFrbInSideData0[10];
float CopyFrbInSideData1[10];
float CopyFrbInSideData2[10];
float CopyFrbInSideData3[10];
float CopyFrbInSideData4[10];
float CopyFrbInSideData5[10];
float CopyFrbInSideData6[10];
float CopyFrbInSideData7[10];
float CopyFrbInSideData8[10];
float CopyFrbInSideData9[10];




double m_FeedDat[2][XYZR_MAX_DATA / 2];
double m_RotateDat[2][XYZR_MAX_DATA / 2];
double m_BendDat[2][XYZR_MAX_DATA / 2];
double m_BendingRadius[2][XYZR_MAX_DATA / 2];
double m_PipeRadius[2][XYZR_MAX_DATA / 2];


char RobotOpPanelDesignButtonState; //버턴을 클릭한 위치를 기록

int MpgServoSelect[MAX_GROUP_COUNT];
double AnguleBuf[MAX_GROUP_COUNT];
int MaxDataServo[MAX_GROUP_COUNT];
double AnguleInterpolationBuf[MAX_GROUP_COUNT][12];
double OldEncoderSpeed[MAX_GROUP_COUNT];
double TotalEncoderSpeed[MAX_GROUP_COUNT];

double BendServoAngleMem[MAX_GROUP_COUNT];
char AngleCheckDirection[MAX_GROUP_COUNT];
double AngleCheck[MAX_GROUP_COUNT];


double RunFeedStartData[MAX_GROUP_COUNT];
double RunRotateStartData[MAX_GROUP_COUNT];
double RunBendStartData[MAX_GROUP_COUNT];



//float GraphicData[3][1000];






















//servo.c//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// 원호보간제어
double ArcLength[MAX_GROUP_COUNT], ArcPx[MAX_GROUP_COUNT], ArcPy[MAX_GROUP_COUNT], ArcRadius[MAX_GROUP_COUNT], ArcStartAngule[MAX_GROUP_COUNT], ArcEndAngule[MAX_GROUP_COUNT], ArcAllAngule[MAX_GROUP_COUNT], ArcLineDist[MAX_GROUP_COUNT], ArcCenter[MAX_GROUP_COUNT], ArcToPointAngule[MAX_GROUP_COUNT], ArcCenterPointAngule[MAX_GROUP_COUNT], ArcXCenterPoint[MAX_GROUP_COUNT], ArcYCenterPoint[MAX_GROUP_COUNT];
double ArcPxBuf[MAX_GROUP_COUNT], ArcPyBuf[MAX_GROUP_COUNT], ArcPxBufNew[MAX_GROUP_COUNT], ArcPyBufNew[MAX_GROUP_COUNT], ArcPxBufOld[MAX_GROUP_COUNT], ArcPyBufOld[MAX_GROUP_COUNT];
char ArcCw[MAX_GROUP_COUNT];

//서보 콘트롤 버퍼
double CmdXYPost = 1000;  //기준시간속도
double CmdObjectPulse[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];		//목표거리
//double CmdRatedRpm[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];		//정격속도 rpm
//double CmdMotorEncoder[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];	//모터 엔코더 수
//double CmdStartSpeedPps[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];	//시작속도
//double CmdAccellTime[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];		//가속시간  //Accell은 정격속도까지 도달하는 시간이다
//double CmdDecellTime[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];		//감속시간  //Decell은 정격속도까지 도달하는 시간이다
double CmdObjectSpeedPps[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];		//목표속도

char AccellDecllState[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];         //가감속 상태   //0==STOP_STATE 1==ACCELL_STATE 2==SPEED_DOWN_STATE 3==CONTINUITY_STATE 4==DECELL_STATE
char ServoStopCommand[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];         //정지상태      //0==NON_STOP 1==SLOW_STOP   2==EMERGENCY_STOP
char DirectionOfRotation[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];      //회전방향      //0 = 정방향  1 = 역방향

//unsigned char HomeExeCmd[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];                       //홈실행명령
//unsigned char HomeExeState[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];                     //홈실행상태

double HoganScale[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
double CoordinateHoganScale[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];

//마스타 연산 버퍼
double MasterRadius[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
double MasterCurveHeight[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
double MasterCurveTime[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];

//연산 버퍼
double RatedSpeed1ms[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];  //정격속도 pulse/1ms
//MotorEncoderRate는 RPM을 1ms의 속도로 환산할때 속도를 빠르게 하기위해서 미리 연산을 해두는 버퍼이다
//(MotorEncoderRate[servo]  =  CmdMotorEncoder[servo] / 60000)    524288 / 60000
// RatedSpeed1ms[servo] = MotorEncoderRate[servo] * CmdRatedRpm[servo];
double MotorEncoderRate[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
double StartSpeed1ms[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];  //시작속도 pulse/1ms
double ObSpeed1ms[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];		//목표속도 pulse/1ms
double AccellRatio[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
double DecellRatio[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
double ExcObjectSpeed[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
long ConstantTime[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];  //등속정수시간

double NowSpeed[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];  //현재속도의 값을 저장한다
double ObjectSpeedBuf[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
double OldObjectSpeedBuf[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
double TotalPulseOut[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
double TotalPulseOutBuf[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
double ChangeSpeed[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
//double InitBuf[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
short ProFileState[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
long ProFileTimeCount[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];

double AccellRadius[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
long AccellCurveHeight[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
long AccellCurveTime[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
long AccellLinerTime[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
double AccellIncreaseInHeight[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
double AccellSpeedScale[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];

double DecellRadius[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
long DecellCurveHeight[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
long DecellCurveTime[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
long DecellLinerTime[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
double DecellIncreaseInHeight[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
double DecellSpeedScale[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
double DecellArea[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];


double TotalPulseOut0[MAX_GROUP_COUNT];
double TotalPulseOut1[MAX_GROUP_COUNT];
double TotalPulseOut2[MAX_GROUP_COUNT];
double TotalPulseOut3[MAX_GROUP_COUNT];
double TotalPulseOut4[MAX_GROUP_COUNT];
double TotalPulseOut5[MAX_GROUP_COUNT];
double TotalPulseOut6[MAX_GROUP_COUNT];

///이더캣 통신 버퍼
double ServoCountWr[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
double ServoCountWrBuf[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];



//robot.c//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//double Axis1HightY[MAX_GROUP_COUNT];
//double Axis1HightZ[MAX_GROUP_COUNT];
//double Arm1Length[MAX_GROUP_COUNT];  //1축암기장
//double Arm2ToArm3Hight[MAX_GROUP_COUNT];  //2축에서3축의높이
double Arm2ToArm3Distance[MAX_GROUP_COUNT];  //2축에서3축의거리
//double Arm2Length[MAX_GROUP_COUNT];  //2축암기장
//double Arm3Length[MAX_GROUP_COUNT];
double Axis2ToAxis3InitAngle[MAX_GROUP_COUNT];
//double Arm5Length[MAX_GROUP_COUNT];
//double Arm6Length[MAX_GROUP_COUNT];     //밴딩박스 중앙(힌지)에서 밴딩핀중앙까지의 거리
//double Arm7Length[MAX_GROUP_COUNT];     //밴딩박스 중앙(힌지)에서 밴딩핀중앙까지의 거리
//double Arm3Width[MAX_GROUP_COUNT];

//double Arm2XLength[MAX_GROUP_COUNT];  //프로파일
//double Arm2YLength[MAX_GROUP_COUNT];
double Arm2Arm3XYAngle[MAX_GROUP_COUNT];
//double Arm3XLength[MAX_GROUP_COUNT];  //카본파이프

double Axis4ToAxis6DiagonalLen[MAX_GROUP_COUNT]; //4축과 6축이 90도를 이룰때 대각선 기장을 미리 연산한다
double AxisAngle[MAX_GROUP_COUNT][GROUP_SERVO_COUNT];


//double LimitAxisAngleUp[MAX_SERVO_MOTOR_COUNT];
//double LimitAxisAngleDown[MAX_SERVO_MOTOR_COUNT];
double ServoScale[MAX_SERVO_MOTOR_COUNT];
//double InitPositionBuf[MAX_SERVO_MOTOR_COUNT]; //서보 초기위치를 기록

double Axis1Point[MAX_GROUP_COUNT][3];
double Axis2Point[MAX_GROUP_COUNT][3];
double Axis3Point[MAX_GROUP_COUNT][3];
double Axis4Point[MAX_GROUP_COUNT][3];
double Axis5Point[MAX_GROUP_COUNT][3];
double Axis6Point[MAX_GROUP_COUNT][3];
double Axis7Point[MAX_GROUP_COUNT][3];
double Axis8Point[MAX_GROUP_COUNT][3];
double Axis9Point[MAX_GROUP_COUNT][3];

double AuxiliaryRobotFingerPoint[MAX_GROUP_COUNT][3];




double Axis5ToAxis2Point[3];	//5번축 기준으로 2번축과거리를 계산한다
double Axis5ToAxis4Point[3];	//5번축 기준으로 4번축과거리를 계산한다
double Axis5ToAxis6Point[3];	//5번축 기준으로 6번축과거리를 계산한다
double Axis5ToAxis7Point[3];	//5번축 기준으로 7번축의 거리를 계산한다

double ToolCoordinateAngle[MAX_GROUP_COUNT][3];
double ToolCoordinateMove[MAX_GROUP_COUNT][3];
double RobotCoordinateAngle[MAX_GROUP_COUNT][3];
double RobotCoordinateMove[MAX_GROUP_COUNT][3];

double ContinuousInterpolationDatNew[MAX_GROUP_COUNT][3];

double Axis5ToAxis2Distance; //5축에서2축까지의 사선거리
double Axis2Axis5LineToArm2Angle; //Arm3Length 이변의 앞에있는각을 구함
double BaseToAxis5Angle; //바닦면과 5축핀의 사선 각도
double Arm2ToArm3Angle; //2축암과 3축암 사이의각도

char BandRadiusPositionFindState[BENDING_ROBOT_COUNT]; //밴딩롤러 반경의 위치를 찾을때
char WorkTogether; //로보트 A B 같이동작
char MovementrDirection; //로보트 A B 동작방향
//char BendAndRoller;
int EncoderStartData[MAX_GROUP_COUNT];

double WireLen = 0;
//double AuxiliaryRobotWirePoint[MAX_GROUP_COUNT][2][3];

char AuxiliaryRobotFingerState[MAX_GROUP_COUNT]; //0일때 핑거의 클램프 1일때 핑거의 롤러위치
double AuxiliaryRobotMove[MAX_GROUP_COUNT]; //CMD_MSBP 에서 보조로보트 이동일때
double AuxiliaryRobotMoveScale[MAX_GROUP_COUNT];
double FeedingLikeABandingRobot[MAX_GROUP_COUNT]; // //CMD_ARTRM 에서 밴딩로보트와 같이 피딩
double FeedingLikeABandingRobotScale[MAX_GROUP_COUNT]; // //CMD_ARTRM 에서 밴딩로보트와 같이 피딩
double AuxiliaryRobotFeed[MAX_GROUP_COUNT]; // //CMD_ARTRM 에서 보조로보트 이동일때
double AuxiliaryRobotFeedScale[MAX_GROUP_COUNT]; // //CMD_ARTRM 에서 보조로보트 이동일때
double AuxiliaryRobotFeedingWhenChangingTools[MAX_GROUP_COUNT]; //CMD_CBP 에서 툴변경시 보조로보트 피딩
double AuxiliaryRobotFeedingWhenChangingToolsScale[MAX_GROUP_COUNT]; //CMD_CBP 에서 툴변경시 보조로보트 피딩

double AuxiliaryRobotFeedingWhenBending[MAX_GROUP_COUNT]; //밴딩중 피딩양만큼 보조로보트도 이동한다
double AuxiliaryRobotFeedingWhenBendingScale[MAX_GROUP_COUNT]; //밴딩중 피딩양만큼 보조로보트도 이동한다
double AuxiliaryRobotRotationWhenBendingScale[MAX_GROUP_COUNT]; //밴딩중 보조로보트의 Z축 회전이 있을때 보조로보트의 회전연산

char FeedingOperationStatusWithOpponentRobot[MAX_GROUP_COUNT]; //상대로봇과 함께 피딩 동작상태
char RotateingOperationStatusWithOpponentRobot[MAX_GROUP_COUNT]; //상대로봇과 함께 회전 동작상태
char OperatesWithAuxiliaryRobot[MAX_GROUP_COUNT]; //보조로봇과 함께 동작
char OperatesWithOpponentAuxiliaryRobot[MAX_GROUP_COUNT]; //상대보조로봇과 함께 동작

char AssistantRobotOperationStatus[MAX_GROUP_COUNT]; //사용자 좌표이동 명령에서 보조로봇 동작상태
double UserCoordinatesRobotRotate[BENDING_ROBOT_COUNT];  //사용자 좌표이동 명령에서 로봇회전

//char AuxiliaryRobotUse[MAX_GROUP_COUNT]; //보조로봇 사용상태
//char WhenTheRobotBendsAuxiliaryRobotSynchronousOperationStatus[MAX_GROUP_COUNT]; //로보트가 밴딩할때 보조로보트 동기동작상태
char AuxiliaryRobotFeedingStatusWhenTheRobotIsFeedingDuringBanding[MAX_GROUP_COUNT]; //밴딩중 로보트가 피딩할때 보조로보트 피딩상태

char FirstCommand_CMD_CBP[MAX_GROUP_COUNT]; //CMD_CBP을 첫음 사용일때

char RelativeRobotMovementIn_CMD_FEED_Command[MAX_GROUP_COUNT]; //CMD_FEED 에서  상대로보트 피딩
char AuxiliaryRobotMovementIn_CMD_FEED_Command[MAX_GROUP_COUNT]; //CMD_FEED 에서  보조로보트피딩
char AuxiliaryRelativeRobotMovementIn_CMD_FEED_Command[MAX_GROUP_COUNT]; //CMD_FEED 에서  상대보조로보트피딩

char OnlyAuxiliaryRobotFeedingMoves[MAX_GROUP_COUNT]; //CMD_ARFEED 보조로봇의 핑거는 이동하지 않고 피딩만 이동
char RelativeAuxiliaryRobotMovementIn_CMD_ARFEED_command[MAX_GROUP_COUNT]; //CMD_ARFEED 명령에서 상대 보조 로봇 이동
//char RobotX_AisxRotationIn_CMD_TAKE_OUT_Command[MAX_GROUP_COUNT]; //CMD_TAKE_OUT 에서  로보트X축회전



double BendServoLeftPosition[2];
double BendServoRightPosition[2];
double BendRollerServoLeftPosition[2];
double BendRollerServoRightPosition[2];

double BendServoStartPosition[2];
double BendServoEndPosition[2];

double BendServoMoveData[2];
double BendStopeServoMoveData[2];
double BendRollerServoMoveData[2];

char ClampControl[2];
double ClampMoveData[2];

short GroupServo[MAX_GROUP_COUNT][GROUP_SERVO_COUNT];
short TotalSlaveCount;
short SlaveServoMotor;


double TAccTime[MAX_GROUP_COUNT] = {NON_DATA, NON_DATA, NON_DATA, NON_DATA, NON_DATA, NON_DATA};
double TDecTime[MAX_GROUP_COUNT] = {NON_DATA, NON_DATA, NON_DATA, NON_DATA, NON_DATA, NON_DATA};


char GroupMoveState[2][5];
char GroupMoveFeedState[2][5];
char GroupMoveStateMem[2][2][5];
char GroupMoveFeedStateMem[2][2][5];

char StartComparison[2] = {0, 0};

double OldBendToolPoint[2][3];

float BendDataMem[2];
float testbuf[30];
float SaveAisxbuf[2][5][7];
float OpenAisxbuf[2][5][7];

//전원을 처음 투입되었을때나 프로그램이 변경 되었을때나 프로그램을 pc로부터 다운 받았을때 mpg로 한싸이클 동작 이후부터 자동동작이 되게한다
//처음 동작할때 모터의 위치를 저장하여  다음부터 모터의 위치를 저장된것과 비교한다
char PositionCompState = 0;
int FrbLineMem[2][2];
int InsideLineMem[2][2];

char GraphicStart = 0;
int GraphicCnt = 0;


double OldNowAxisAngle[MAX_SERVO_MOTOR_COUNT];
int MpgRunState[2];

char ServoErrorGroup = 0;
char ServoErrorNumber = 0;


double LimiitErrorBuf[MAX_GROUP_COUNT][MAX_SERVO_MOTOR_COUNT][3];

int CycleTimeMin, CycleTimeSec;
int CycleStartTime, CycleEndTime;
int CycleTime;


float MpgSpeed, MpgSpeedOld, CurrentSpeed, MpgSpeedDistance;
int MpgEncoderOld;
int MpgCw, MpgCcw;

char WorkCountIncreases = 0; //작업카운터 1증가
char WorkCompleteAlarm = 0;


double RotationAngleWhenBendingRobotMovesToThePipePosition[4]; //밴딩로봇 파이프 위치로 이동시 회전각도
char RotationAngleWhenBendingRobotMovesToThePipePositionState[4]; //밴딩로봇 파이프 위치로 이동시 회전각도 상태

char TakeOutSensorCheckState = 0;

int ProgramPassWordTimer = 0;
int ParameterPassWordTimer = 0;

double tspeed = 0;
char BendingToolGraphicDispState = 0;

char SupplyAreaSensorStop = 0;







