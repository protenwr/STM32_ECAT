/*
 * main.h
 *
 *  Created on: 2022. 5. 1.
 *      Author: WIN10
 */

#ifndef SRC_USER_KMAIN_H_
#define SRC_USER_KMAIN_H_


//
//#include <math.h>
//
//#include <stdio.h>
//#include "string.h"
//
//#include "config.h"
//#include "drv_lcd.h"
//#include "adc.h"
//#include "fatfs.h"
//#include "lwip.h"
//#include "usb_host.h"
//
//#include "kcalib.h"
//#include "ar1020.h"
//#include "s25lf.h"
//#include "user/lcd.h"
//
//
//
//
//
//
//#include "Ether/soem/ethercatmain.h"
//#include "Ether/Master_ec.h"
//#include "../err.h"
//#include "Ether/globals.h"
//#include "Ether/pdo.h"
//
//
//#include "socket.h"
//#include "Wiznet/Ethernet/W5300/w5300.h"
//
//#include "user/parameter.h"
//
//
//
//#include "user/xyz/XyzCommand.h"
//#include "user/servo/Servo.h"
//
//#include "user/robot/RobotCommand.h"
//#include "user/robot/Robot.h"







#include <math.h>

#include <stdio.h>
#include "string.h"

#include "config.h"
#include "drv_lcd.h"
#include "adc.h"
#include "fatfs.h"
//#include "lwip.h"
#include "usb_host.h"

#include "kcalib.h"
#include "ar1020.h"
#include "s25lf.h"
#include "../lcd.h"









#include "socket.h"
#include "Wiznet/Ethernet/W5300/w5300.h"
#include "wizchip_conf.h"







#include "stm32_hal_legacy.h"
#include "drv_backup_ram.h"

#include "mt6835.h"
#define POST_TIME_1MS  48000

/*
64k BANK는 125개이다
S25 시리얼플래쉬 0
64k BANK 0 ~ 5 는 폰트 영역
64k BANK 6 ~ 11 는 기계사진 영역
64k BANK 12 는 터치 데이타 영역
64k BANK 13 는 파라메타 영역

S25 시리얼플래쉬 1
64k BANK 0 ~ 79 는 데이타 영역
*/
/*
#define TOUCH_AREA                0
#define PARAMETER_AREA            1

#define FONT_AREA_12              2
#define FONT_AREA_16              3  //2ea
#define FONT_AREA_24              5  //3ea
#define MACHINE_AREA              8  //5ea
#define LOGO_AREA                 13

#define LOCK_DATA                 	20
#define SERVO_PARAMETER           	21
#define ROBOT_ARM_PARAMETER	      	23
#define BOARD_DATA                	24

#define SERVO_REDUCER				25
#define SERVO_PARAMETER1          	26
#define SLAVE_COUNT_AND_INPOSITION	27
#define SERVO_INPOSITION			28
#define SERVO_SENSOR_SETUP			29
#define MAIN_GROUP_SETUP			30
#define XYZ_GROUP_SETUP				31
#define INOUTPUT_CONTROL_SETUP	    32







//#define MAIN_SCREEN_COLOR (160<<16 | 227<<8 | 177)
#define MAIN_SCREEN_COLOR 0xc8c8c8
#define MAIN_HEAD_COLOR (180 << 16 | 200 << 8 | 146)
#define  FILE_COLOR   (234<<16 | 150<<8 | 46)
#define  NUMBER_COLOR   (86<<16 | 192<<8 | 132)
#define  ADD_COLOR   (91<<16 | 187<<8 | 187)
#define  APB_COLOR   (164<<16 | 160<<8 | 40)
#define  ENTER_COLOR   (247<<16 | 150<<8 | 100)
#define  SELECT_COLOR  LCD_COLOR_RED











#define PI()   3.1415926535897932384626433832795
#define DegreesToRadians (PI() / 180.0)
#define RadiansToDegrees (180.0 / PI())





#define  GROUP_UN_USE			    0
#define  UNIVERSAL_ROBOT_GROUP_USE	1
#define  XYZ_ROBOT_GROUP_USE	    2

#define  SERVO_UN_USE	(-1)
#define  SENSOR_UN_USE	(-1)
//#define  NO_SERVO_STOP	(-1)
//#define  NO_SERVO_ONOFF	(-1)

//방향
#define  SERVO_CW	0  //시계방향
#define  SERVO_CCW	1  //반시계방향
#define  CW		0  //시계방향
#define  CCW	1  //반시계방향
#define  UP		0  //
#define  DOWN	1  //


#define  OFF	0
#define  ON		1
#define ABSOLUTE	0
#define RELATIVE	1
#define MANUAL	0
#define AUTO	1


//보간동작상태
#define  NON_INTERPOLATION			0 //보간상태없음
#define  LINEAR_INTERPOLATION		1 //직선보간동작상태
#define  CIRCULAR_INTERPOLATION		2 //원호보관동작상태
//서보동작상태
#define  POSITION_MODE	0
#define  VELOCITY_MODE	1
#define  TORQUE_MODE	2
//서보정지방법
#define NON_STOP		    0  //스톱 안한다
#define SLOW_STOP		    1  //감속정지
#define EMERGENCY_STOP	    2  //급속정지(알람발생과 관계업이)

//원점찾기방법
#define  NO_HOME				0
#define  HOME_METHOD_SENSOR		1
#define  HOME_METHOD_BATTERY	2
//원점상태
#define  HOME_ERROR		-2
#define  HOME_COMPLETE	-1
#define  HOME_STOP		0
#define  HOME_START		1

//프로파일시작
#define  PROFILE_STOP		0
#define  PROFILE_START		1

//보간
#define  NO_INTERPOLATION	0
#define  INTERPOLATION		1

#define SERVO_POWER_ALL_ON  100
#define SERVO_POWER_ALL_OFF 101
*/








//
////서보 초기화 관련 메세지
//#define BEFOER_ETHERCAT_INITIALIZATION  				0   //초기화실행전
//#define ETHERCAT_INITIALIZING_COMPLETE  				1   //초기화완료
//#define ETHERCAT_INITIALIZING           				2   //초기화중
//#define ETHERCAT_INITIALIZING_SAFE_OP_ERROR     		3   //초기화 SAFR_OP 에러
//#define ETHERCAT_INITIALIZING_OPERATIONAL_ERROR 		4   //초기화 OP 에러
//#define ETHERCAT_INITIALIZING_POWER_CABLE_ERROR			5   //초기화 전원또는 케이블에러
//#define ETHERCAT_INITIALIZING_MANY_SLAVE_COUNT_ERROR 	6   //초기화 슬레이브수가 많은 에러
//#define ETHERCAT_INITIALIZING_FEWER_SLAVE_COUNT_ERROR 	7   //초기화 슬레이브수가 적은 에러
//#define ETHERCAT_INITIALIZING_ERROR 					8   //초기화에러
//









/*
S25FL164  8MBYTE   64K  128개
S25FL256  32MBYTE  64K  512개

S25 시리얼플래쉬 0
64k BANK 0 ~ 5 는 폰트 영역
64k BANK 6 ~ 11 는 기계사진 영역
64k BANK 12 는 터치 데이타 영역
64k BANK 13 는 파라메타 영역

S25 시리얼플래쉬 1
64k BANK 0 ~ 79 는 데이타 영역
*/

#define TOUCH_AREA                0
#define PARAMETER_AREA            1

#define FONT_AREA_12              2
#define FONT_AREA_16              3  //2ea
#define FONT_AREA_24              5  //3ea
#define MACHINE_AREA              8  //5ea
#define LOGO_AREA                 13

#define LOCK_DATA                 20
//#define SERVO_PARAMETER           21
#define ROBOT_PARAMETER		      23
#define BOARD_DATA                24
#define WIFI_DATA                 25
#define ANGLE_MEASUREMENT         26



#define MAX_SERVO_MOTOR_COUNT	(33)

#define GROUP_A                 0
#define GROUP_B                 1
#define GROUP_C                 2
#define GROUP_D                 3
#define GROUP_E                 4
#define GROUP_F                 5

#define MAX_GROUP_COUNT			6 //천체그룹수
#define GROUP_SERVO_COUNT		7 //그룹별 모터수
#define GROUP_SERVO_COUNT_BUF	(GROUP_SERVO_COUNT + 1) //그룹별 보간버퍼
#define GROUP_INTERPOLATION_BUF	(GROUP_SERVO_COUNT_BUF - 1) //그룹별 마지막 보간버퍼
#define  SERVO_UN_USE	(-1)

#define BENDING_ROBOT_COUNT	2

#define  ROBOT_AXIS1		0
#define  ROBOT_AXIS2		1
#define  ROBOT_AXIS3		2
#define  ROBOT_AXIS4		3
#define  ROBOT_AXIS5		4
#define  ROBOT_AXIS6		5

#define  BEND_SERVO			3	//밴딩
#define  BEND_STOPE_SERVO	4 	//밴딩 스토퍼
#define  BEND_ROLLER_SERVO	5	//밴딩 롤러

#define  FEED_SERVO			6

#define  CHUCK_SERVO		0
#define  CHUCK_SERVO_ROTATE	1

#define  SUPPLY_SEPARATION	0
#define  SUPPLY_MOVE		1
#define  SUPPLY_UP_DOWN		2




#define  NON_DATA		9999999
#define  CANCEL_DATA	9999998
#define  FRB_DATA		9999997
#define  NOT_DATA		9999996

#define  ROBOT_COORDINATE_SYSTEM		0  //로보트 좌표계
#define  MACHINE_COORDINATE_SYSTEM		1  //기계 좌표계

#define PI()   3.1415926535897932384626433832795
#define DegreesToRadians (PI() / 180.0)
#define RadiansToDegrees (180.0 / PI())

#define NUMBER_OF_BENDING_TOOL_RADIUS	4  //밴딩툴 반경갯수 //밴딩홈 단수
#define BENDING_POINT_COUNT  4 //밴딩툴의 밴딩반경 수
#define CONTINUOUS_INTERPOLATION_BUFFER_COUNT  10 //연속보간 버퍼 수

#define COORDINATE_DATA_TO_PULSE_SCALE		40000



#define XAxis 0
#define YAxis 1
#define ZAxis 2
#define XYZRT_BENDING_RADIUS	3
#define XYZRT_PIPE_RADIUS		4


#define OPEN	0
#define CLOSE	1

#define LINE_COMMAND	1
#define ARC_COMMAND		2
#define IO_COMMAND		3

#define CLAMP			0
#define GUIDE			1

#define COMMAND			0
#define RADIUS			1  //반경이 양수일때는 시계방향이고 음수일때는 반시계 방향으로 회전한다
#define START_ANG		2
#define END_ANG			3 //mpg로 동작할때 역회전시에만 사용됨
#define LENGTH			4

#define MOVE_DIRECTION	3 //직선이동시 이동방향
#define BACK_OR_FRONT	0
#define UP_OR_DOWN		1




#define SERVO_POWER_ALL_ON  100
#define SERVO_POWER_ALL_OFF 101



#define  RT_FILE_PANEL_BUTTON_NEW			1
#define  RT_FILE_PANEL_BUTTON_OPEN			2
#define  RT_FILE_PANEL_BUTTON_SAVE			3
#define  RT_FILE_PANEL_BUTTON_FILE  	    4
#define  RT_FILE_PANEL_BUTTON_PARAMETER		5
#define  RT_FILE_PANEL_BUTTON_SETUP 		6
#define  RT_FILE_PANEL_BUTTON_MANUAL		7
#define  RT_FILE_PANEL_BUTTON_FRB			8
#define  RT_FILE_PANEL_BUTTON_RUN			9
#define  RT_FILE_PANEL_BUTTON_ROBOTA_AUTO	10
#define  RT_FILE_PANEL_BUTTON_ROBOTB_AUTO	11
#define  RT_FILE_PANEL_BUTTON_ROBOTAB_AUTO	12
#define  RT_FILE_PANEL_BUTTON_ROBOTA_STEP	13
#define  RT_FILE_PANEL_BUTTON_ROBOTB_STEP	14
#define  RT_FILE_PANEL_BUTTON_ROBOTAB_STEP	15
#define  RT_FILE_PANEL_BUTTON_ROBOTA_MPG	16
#define  RT_FILE_PANEL_BUTTON_ROBOTB_MPG	17
#define  RT_FILE_PANEL_BUTTON_ROBOTAB_MPG	18
#define  RT_FILE_PANEL_BUTTON_ROBOTA_STOP	19
#define  RT_FILE_PANEL_BUTTON_ROBOTB_STOP	20
#define  RT_FILE_PANEL_BUTTON_ROBOTAB_STOP  21



#define BEFOER_ETHERCAT_INITIALIZATION  0   //초기화실행전
#define ETHERCAT_INITIALIZING_COMPLETE  1   //초기화완료
#define ETHERCAT_INITIALIZING           2   //초기화중
#define ETHERCAT_INITIALIZING_ERROR     3   //초기화에러







#define FRB_MAX_LINE 50
#define XYZ_MAX_LINE 100
#define XYZR_MAX_DATA		100

#define NO_NAME_FILE_NO 120
#define FILE_NAME_CNT 12
#define MAXFILE        120






#define STOP_STATE		0
#define AUTO_STATE		1
#define STEP_STATE		2
#define MPG_STATE		3
#define AUTO_END_STATE	4
#define ERROR_STATE		5

#define STEP_STOP		0
#define STEP_RUN		1

#define WAIT_STATE_NON			0
#define WAIT_STATE_WAIT			1
#define WAIT_STATE_RUN			2
#define WAIT_STATE_WAIT_CHECK	3

#define ON		1
#define OFF		0

#define REL		0
#define ABS		1
#define LEFT	2
#define RIGHT	3
#define FDPO	4  //피딩위치


//공급장치
#define SUPPLY_UP_DOWN_DOWN_POSITION            0 //300mm
#define SUPPLY_UP_DOWN_DOWN_POSITION_1          1 //2mm
#define SUPPLY_UP_DOWN_DOWN_POSITION_2          2 //-10mm
#define SUPPLY_MOVE_FRONT_POSITION            	3 //-200mm
#define SUPPLY_MOVE_SCANNER_POSITION           	4 //200mm
#define SUPPLY_MOVE_TAKE_OUT_POSITION           5 //495mm

#define SUPPLY_SERVO_MOTOR_MANUAL_SPEED         7 //모터수동속도
#define SUPPLY_AND_BENDING_DEVIATION            8 //파이프공급장치 및 벤딩머신의 위치편차
#define SUPPLY_USE                              9 //공급장치사용
#define SUPPLY_SENSE_TIMER                      10 //센서 유지 타이머







//#define MAIN_SCREEN_COLOR (160<<16 | 227<<8 | 177)
#define MAIN_SCREEN_COLOR 0xc8c8c8

#define MAIN_HEAD_COLOR (180 << 16 | 200 << 8 | 146)
#define  FILE_COLOR   (234<<16 | 150<<8 | 46)
#define  NUMBER_COLOR   (86<<16 | 192<<8 | 132)
#define  ADD_COLOR   (91<<16 | 187<<8 | 187)
#define  APB_COLOR   (164<<16 | 160<<8 | 40)
#define  ENTER_COLOR   (247<<16 | 150<<8 | 100)
#define  SELECT_COLOR  LCD_COLOR_RED

//#define 	MAIN_SCREEN_COLOR 			0xc8c8c8
#define		NEW_BOTTON					0xe4e68e //(234<<16 | 150<<8 | 46)
#define		OPEN_BOTTON					0xbdc1ab //(86<<16 | 192<<8 | 132)
#define		SAVE_BOTTON					0xfdc7e5 //(91<<16 | 187<<8 | 187)
#define		TOOL_BOTTON					0xeddca5 //(164<<16 | 160<<8 | 40)
#define		PRDGRAM_BOTTON				0xe3dd69 //(247<<16 | 150<<8 | 100)
#define		AUTO_BOTTON					0x84ddc1  //(247<<16 | 150<<8 | 100)
#define		MANUAL_BOTTON				0x80e192 //(247<<16 | 150<<8 | 100)
#define		EXIT_BOTTON					(247<<16 | 150<<8 | 100)






//에러 종류
#define ROBOTA_FINGER_ROTATE_CY_SENSOR_ERROR	1
#define ROBOTB_FINGER_ROTATE_CY_SENSOR_ERROR	2
#define ROBOTA_FINGER_CY_SENSOR_ERROR			3
#define ROBOTB_FINGER_CY_SENSOR_ERROR			4
#define ROBOTC_FINGER_CY_SENSOR_ERROR			5
#define ROBOTD_FINGER_CY_SENSOR_ERROR			6
#define CHUCK_SENSOR_ERROR						7 //척 파이프 감지
//#define ROBOTA_BENDING_HEAD_SENSOR_ERROR		8
//#define ROBOTB_BENDING_HEAD_SENSOR_ERROR		9
#define ROBOTA_FINGER_SENSOR_ERROR				10
#define ROBOTB_FINGER_SENSOR_ERROR				11
#define ROBOTC_FINGER_SENSOR_ERROR				12
#define ROBOTD_FINGER_SENSOR_ERROR				13
#define SUPPLY_WORK_READY_ERROR					14

//#define ROBOTA_FINGER_FR_CY_SENSOR_ERROR		15
//#define ROBOTB_FINGER_FR_CY_SENSOR_ERROR		16

#define TEKE_OUT_ROTATE_CYLINDER_LEFT_SENSOR_ERROR		17
#define RTEKE_OUT_ROTATE_CYLINDER_RIGHT_SENSOR_ERROR	18

#define ROBOTA_BENDING_FINGER_PIPE_CHECK_SENSOR_ERROR		19 //밴딩로보트A 핑거 파이프 감지 센서
#define ROBOTB_BENDING_FINGER_PIPE_CHECK_SENSOR_ERROR		20 //밴딩로보트B 핑거 파이프 감지 센서

#define AUXILIARY_ROBOTC_FINGER_PIPE_CHECK_SENSOR_ERROR		21 //보조로보트A 핑거 파이프 감지 센서
#define AUXILIARY_ROBOTD_FINGER_PIPE_CHECK_SENSOR_ERROR		22 //보조로보트B 핑거 파이프 감지 센서









// InBuf
//#define IESTOP_SW 		        0 //파워 전원차단, 서보 브레이크 전원 차단 //컨트롤 전원은 차단하지 않는다
#define IROBOTA_STEPRUN_SW 	    1
#define IROBOTA_AUTO_SW 		2
#define ISTOP_SW 		        3 //자동일때 스텝으로 변경한다
#define IAUTO_MANUAL            4 //셀렉트 스위치사용  //자동일때 수동으로 변경하면 감속 정지한다 //자동 상태일때이고 정지 버턴이 OFF일때 자동시작 할수있다
#define IROBOT_AB_STEPRUN_SW    5
#define IROBOT_AB_AUTO_SW       6
#define IROBOTB_STEPRUN_SW 	    7
#define IROBOTB_AUTO_SW         8



#define IMPG_SELECT_2 	            9
#define IMPG_SELECT_1 	            10
#define IMPG_SELECT_0 	            11
#define IMPG_SCALE_1 	            12
#define IMPG_SCALE_0 	            13

#define IROBOTA_FINGER_WIRE_CHECK			14 //밴딩로보트A 핑거 파이프 유무 센서
#define IROBOTB_FINGER_WIRE_CHECK			15 //밴딩로보트B 핑거 파이프 유무 센서


#define IROBOTC_FINGER_WIRE_CHECK			17 //보조로보트C 핑거 파이프 유무 센서
#define IROBOTD_FINGER_WIRE_CHECK			16 //보조로보트D 핑거 파이프 유무 센서


#define IROBOTA_FINGER_ROTATE_FRONT 		18 //밴딩로보트 회전 실린더
#define IROBOTA_FINGER_ROTATE_REVERSE		19 //밴딩로보트 회전 실린더
#define IROBOTA_FINGER_FRONT 				20 //밴딩로보트 핑거 실린더
#define IROBOTA_FINGER_REVERSE				21 //밴딩로보트 핑거 실린더

#define IROBOTB_FINGER_ROTATE_FRONT 		22 //밴딩로보트 회전 실린더
#define IROBOTB_FINGER_ROTATE_REVERSE		23 //밴딩로보트 회전 실린더
#define IROBOTB_FINGER_FRONT 	            24 //밴딩로보트 핑거 실린더
#define IROBOTB_FINGER_REVERSE              25 //밴딩로보트 핑거 실린더

#define IROBOTC_FINGER_FRONT 	            28 //보조로보트 핑거 실린더
#define IROBOTC_FINGER_REVERSE              29 //보조로보트 핑거 실린더

#define IROBOTD_FINGER_FRONT 	            26 //보조로보트 핑거 실린더
#define IROBOTD_FINGER_REVERSE              27 //보조로보트 핑거 실린더
#define ICHUCK_PIPE_CHECK                   30 //척 파이프감지 근접스위치
//#define      			31

//#define IROBOTA_FINGER_FR_FRONT			32 //밴딩로보트A 전후 실린더
//#define IROBOTA_FINGER_FR_REVERSE			33 //밴딩로보트A 전후 실린더
//#define IROBOTB_FINGER_FR_FRONT			34 //밴딩로보트B 전후 실린더
//#define IROBOTB_FINGER_FR_REVERSE			35 //밴딩로보트B 전후 실린더

#define ITEKE_OUT_ROTATE_CYLINDER_LEFT_FRONT		36 //배출 좌측회전실린더 전진센서
#define ITEKE_OUT_ROTATE_CYLINDER_LEFT_REVERSE		37 //배출 좌측회전실린더 후진센서

#define ITEKE_OUT_ROTATE_CYLINDER_RIGHT_FRONT		38 //배출 우측회전실린더 전진센서
#define ITEKE_OUT_ROTATE_CYLINDER_RIGHT_REVERSE		39 //배출 우측회전실린더 후진센서

//#define  	            40
//#define  	            41
//#define  	            42
//#define  	            43
//#define  	            44
//#define  	            45
//#define  	            46
//#define  				47

#define ILEFT_RIGHT_DOOR_SWITCH				44 //왼쪽문 오른쪽문 스위치			 //자동일때 스텝으로 변경한다
#define ISUPPLY_GATE_AREA_SWITCH		45 //공급 에리어 스위치		 //자동일때 스텝으로 변경한다
#define ITAKE_OUT_AREA_SWITCH			46 //배출 에리어 스위치		 //자동일때 스텝으로 변경한다
//#define ITAKE_OUT_AREA_SWITCH				47 //배출 에리어 스위치		 //자동일때 스텝으로 변경한다


//조작 스위치
//#define ISUPPLY_ESTOP_SW				     	48 //공급 비상정지
#define ISUPPLY_SELECT_SW_0			   			49 //
#define ISUPPLY_SELECT_SW_1			   			50 //
#define ISUPPLY_SELECT_SW_2			   			51 //
#define ISUPPLY_SELECT_SW_3			   			52 //

#define ISUPPLY_STOP_SW				   			53 //
#define ISUPPLY_CW_SW				   			54 //
#define ISUPPLY_CCW_SW				   			55 //



#define ISUPPLY_PIPE_FIND_SENSE     			58 //파이프 찾기 센서
#define ISUPPLY_PIPE_HEIGHT_CHECK_SENSE     	59 //파이프 높이체크 센서

#define ISUPPLY_PIPE_HEIGHT_CHECK_CY_FRONT     	60 //파이프 높이체크 실린더 전진센서
#define ISUPPLY_PIPE_HEIGHT_CHECK_CY_REVERSE   	61 //파이프 높이체크 실린더 후진센서
#define ISUPPLY_PIPE_MAGNET_CY_FRONT     		62 //파이프 자석 실린더 전진센서
#define ISUPPLY_PIPE_MAGNET_CY_REVERSE     		63 //파이프 자석 실린더 후진센서
#define ISUPPLY_PIPE_CLAMP_CY_FRONT     		64 //파이프 클램프 실린더 전진센서
#define ISUPPLY_PIPE_CLAMP_CY_REVERSE     		65 //파이프 클램프 실린더 후진센서
#define ISUPPLY_PIPE_LEFT_FINGER_CY_FRONT		66 //파이프 좌측 핑거 실린더 전진센서
#define ISUPPLY_PIPE_LEFT_FINGER_CY_REVERSE		67 //파이프 좌측 핑거 실린더 후진센서
#define ISUPPLY_PIPE_RIGHT_FINGER_CY_FRONT		68 //파이프 우측 핑거 실린더 전진센서
#define ISUPPLY_PIPE_RIGHT_FINGER_CY_REVERSE	69 //파이프 우측 핑거 실린더 후진센서

#define ISUPPLY_ALIGNMENT_CY_FRONT          	70 //정열 실린더
#define ISUPPLY_ALIGNMENT_CY_REVERSE        	71 //정열 실린더
#define ISUPPLY_ALIGNMENT_TOUCH_SENSE       	72 //정열 터치 센서
#define ISUPPLY_ALIGNMENT_PIPE_SENSE_LEFT      	73 //정열 좌측 파이프 감지 센서
#define ISUPPLY_ALIGNMENT_PIPE_SENSE_RIGHT     	74 //정열 우측 파이프 감지 센서
#define ISUPPLY_PIPE_LEFT_FINGER_PIPE_SENSE    	75 //파이프 좌측 핑거 실린더 파이프 감지 센서
#define ISUPPLY_PIPE_RIGHT_FINGER_PIPE_SENSE  	76 //파이프 우측 핑거 실린더 파이프 감지 센서

#define ISUPPLY_AREA_SWITCH						77 //공급 에리어 스위치







//OutPutBuf
#define OROBOTA_FINGER_ROTATE_ON		0
#define OROBOTA_FINGER_ROTATE_OFF		1
#define OROBOTA_FINGER_ON_OFF           2

#define OROBOTB_FINGER_ROTATE_ON		3
#define OROBOTB_FINGER_ROTATE_OFF		4
#define OROBOTB_FINGER_ON_OFF			5

#define OROBOTC_FINGER_ON_OFF		    7
#define OROBOTD_FINGER_ON_OFF		    6

#define OTAKE_OUT_ROTATE    			10


//#define OROBOTA_FINGER_FR_ON_OFF		14
//#define OROBOTB_FINGER_FR_ON_OFF		15

#define OLEFT_DOOR_SWITCH_POWER				11 //왼쪽문 오른쪽문 스위치 전원공급
//#define ORIGHT_DOOR_SWITCH					12 //오른쪽문 스위치 전원공급

//공급장치
#define OSUPPLY_PIPE_HEIGHT_CHECK_CY  	16 //파이프 높이체크 실린더
#define OSUPPLY_PIPE_MAGNET_CY  		17 //파이프 자석 실린더
#define OSUPPLY_PIPE_CLAMP_CY  			18 //파이프 클램프 실린더
#define OSUPPLY_PIPE_FINGER_CY 			19 //파이프 분리핑거 실린더
#define OSUPPLY_PIPE_ALIGNMENT_CY  		20 //파이프 정열 실린더


#define OSUPPLY_LAMP        22
#define OBREAK_ROBOTA       23
#define OBREAK_ROBOTB       24
#define OBREAK_ROBOTC       25
#define OBREAK_ROBOTD       26
#define OBREAK_ROBOTE       27
#define OBREAK_ROBOTF       28
#define OAUTO_LAMP          29
#define OSTEP_LAMP          30
#define OERROR_LAMP 		31




#define SUPPLY_HEIGHT_CHECK_CY_REVERSE_ERROR		1
#define SUPPLY_PIPE_MAGNET_CY_REVERSE_ERROR			2
#define SUPPLY_PIPE_CLAMP_REVERSE_CY_ERROR			3
#define SUPPLY_PIPE_LEFT_FINGER_CY_REVERSE_ERROR	4
#define SUPPLY_PIPE_RIGHT_FINGER_CY_REVERSE_ERROR	5
//#define SUPPLY_ALIGNMENT_CY_REVERSE_ERROR			6
#define SUPPLY_TAKE_OUT_WORK_ERROR					7 //배출에 재료가 한쪽 센서만 ON일때
#define SUPPLY_SCANNER_ERROR						8 //스캔완료후 재료가 없을때
//#define SUPPLY_PIPE_CLAMP_ERROR						9 //파이프 클램프에러
#define SUPPLY_DOWN_ERROR	     					10 //상하 하강후 재료가 없을때







//---------------------------------main.c--------------------------------------
//extern unsigned short  TotalSlave; //전체슬레이브수
//extern unsigned short  ServoMotor; //서보모터수
extern char EcatInitState; //초기화 상태
extern unsigned short NowSlaveCount; //현재 연결되어 있는 슬레이브수
extern int StateReadTime;

extern void TimeDisplay(void);



extern void SoftReset(void);
















extern char wifi_ssid[32]; // AP의 SSID
extern char wifi_password[32];// AP의 비밀번호


extern char Language;
extern char str[300];

//kmain.c
extern float TOUCH_CLB[6]; //
extern unsigned short TouchX,TouchY; //



extern char InternalFileSave;
extern int FatTime;
extern int FileNo;
extern int RtFilePanelButton;
extern volatile unsigned short OutPutBuf1,OutPutBuf2,InBuf1,InBuf2,InBuf3,InBuf4,InBuf5; //입출력 버퍼
extern char TestMode;
//타이머
extern int IntDelayCount,MassageIntDelayCount; //타이머로사용 인터럽터 내부에서 카운터함
extern int IntToggleCount; //디스플레이 타이머로사용 인터럽터 내부에서 카운터함
extern int BelTimer; //0이 아니면 인터럽터에서 뷰져를 울린다?
extern int CycleTimer;  //자동시에 한싸이클을 체크하기 위해사용


//파일명버퍼
extern char OpenFileName[60];

#define FRB 	1
#define MOV 	2

//FRB
extern char EditAreaState[2];
extern short FrbStartLine[2];
extern short FrbSelectLine[2];
extern short FrbAreaTouchStateX[2];
extern short FrbAreaTouchStateY[2];
extern short InsideAreaTouchStateX[2];
extern short InsideAreaTouchStateY[2];




extern int EStopErrorBuffer;   //인터럽터에서 에러가 발생하면 에러 내용을 저장하는 버퍼
extern int SupplyEStopErrorBuffer;   //인터럽터에서 에러가 발생하면 에러 내용을 저장하는 버퍼
//#include "KDataSend.h"
extern char EtherCatInitState;  //이더캣 초기화상태
extern char *MassPtr0,*MassPtr1,*MassPtr2,*MassPtr3;

extern int ServoOnTimer;
extern int ExcTimeChk[10];

extern char DispState[BENDING_ROBOT_COUNT];
extern char ButtonDisp;
extern char IoErrorNumber;
extern int rrtcnt[2];

extern volatile char CommunicationError;  //0.1초동안 통신이 되지 않으면 에러처리를 하기위한 카운터

extern int ParameterRobotSelect;
extern int ProgramRobotSelect;

extern char SupplyAutoState;
extern char SupplyStepFg;
extern char SupplyStepCnt;
extern short SupplyTimer;
extern short SupplyErrorTimer;
extern char SupplyErrorNo;
extern char SupplyComplete;

extern short SupplyAlignmentTimer;

extern char SupplyHomeStepCnt;
extern short SupplyHomeTimer;

extern unsigned short OutPutBuf1M,OutPutBuf2M,InBuf1M,InBuf2M,InBuf3M,InBuf4M,InBuf5M;
extern char ParameterState;

extern double ManualStartBendAngle[2][4];
extern double ManualSpringBack[2][4];
extern double ManualBendAngle;
extern double ManualBendRollerRadius[2][4];
extern double ManualScale;
extern double ManualAng45;

extern float FrbToolRadiusToRadius[2][4];
extern float FrbBendingAngleToAngle[2][FRB_MAX_LINE]; //FRB밴딩각도에 대한 변경된 밴딩각도
extern float FrbBendingAngleToArcLen[2][FRB_MAX_LINE]; //FRB밴딩각도에 대한 호기장
extern float FrbFeedingToFeeding[2][FRB_MAX_LINE]; //FRB피딩에 대한 변경된 피딩
extern float FrbBendingAngleToSpringBackAngle[2][FRB_MAX_LINE]; //FRB밴딩각도에 대한 스프링백각도
//extern float FrbBendingAngleToSpringBackFeeding[2][FRB_MAX_LINE]; //FRB밴딩각도에 대한 스프링백피딩
extern float RunEndPipeLength[2];
//extern float Data90[2][4]; //90도를 밴딩하고 측정한한 결과를 저장   //3단 86.4   4단 85.46

struct MeasurementData
{
	float BendRadius; //밴딩반경
	float BendAngle; //밴딩각도
	float DelayTime; //밴딩후지연시간
	float Data[4][300];
	char Point;
	short DispStart;
	short WorkLine;
	char AngleMeasurementSelect[5];
	float Data90[4];
	float SetupMeasuringAngle;
};
extern struct MeasurementData MeasurementDat[2];

extern char MeasurementMode;
extern char MeasurementBendingCount;
extern float MeasurementFeed;
extern float MeasurementRotate;
extern float MeasurementStartAngle;

extern char ManualDispStop;

extern char PipeFreeControl;

extern char PipeSupply;

//extern char SupplyMachineControlState;
//extern char SupplyMachineControlNumber;
//extern char SupplyMachineControlCwButton;
//extern char SupplyMachineControlCcwButton;
//extern char SupplyMachineControlEStopButton;

extern char MpgScale;
extern char MpgScaleOld;
extern char MpgSelect;
extern char MpgSelectOld;
extern char PortableMpgState;
extern char LimitRelease; //제한 해제

extern char ManualAutoState;
extern int GateStopTimer;





//extern char AutomaticChuckPosition; //자동시 파이프 이동을 위해 척을 오픈



struct MemoryData {
 	double NowAxisAngle[MAX_SERVO_MOTOR_COUNT]; //현재각도
 	double SpringBackBending[2];
 	//double SpringBackFeeding[2];
 	int RunFrbLine[2];
 	int RunInSideLine[2];
 	int BendingPositionCnt[NUMBER_OF_BENDING_TOOL_RADIUS * 2];  //밴딩툴의 밴딩위치 선택 번호  //보조로봇에서 ㅤㅎㅑㅁ수룰 부를때에 필요없이 호출하므로 4개를 만든다
 	int BendingPositionCntMem[NUMBER_OF_BENDING_TOOL_RADIUS * 2];  //밴딩툴의 밴딩위치 선택 번호  //보조로봇에서 ㅤㅎㅑㅁ수룰 부를때에 필요없이 호출하므로 4개를 만든다
 	double RunWireRotate;
 	char RobotWait[2]; //1==대기  2==동작 //2는 상대방이 대기 상태가 될때까지 대기하고 있다가 상대방이 대기 상태가되면 동작한다
 	char RobotWaitNumber[2];
 	double WirePosition[3];
 	char WhenTheRobotBendsAuxiliaryRobotSynchronousOperationStatus[2]; //로보트가 밴딩할때 보조로보트 동기동작상태
 	char AuxiliaryRobotUse[2];

 	char SypplyCommandFg;					 //opengl에서 사용하는 밴딩위치
};
extern struct MemoryData MemoryDat;



#pragma pack(push, 1)
typedef struct {
	long sent_count;
	float tmp;
	double NowAxisAngle[MAX_SERVO_MOTOR_COUNT];
}MemoryDataWrite;
#pragma pack(pop)


#pragma pack(push, 1)
typedef struct {
	long sent_count;
	float tmp;
	double NowAxisAngle[MAX_SERVO_MOTOR_COUNT];
}MemoryDataRead;
#pragma pack(pop)



//파라메타
struct ParameterData {
	double CmdRatedRpm[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];		//정격속도 rpm  384
	double CmdMotorEncoder[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];	//모터 엔코더 수  384
	double CmdStartSpeedPps[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];	//시작속도  384
	double CmdAccellTime[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];		//가속시간  //Accell은 정격속도까지 도달하는 시간이다  384
	double CmdDecellTime[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];		//감속시간  //Decell은 정격속도까지 도달하는 시간이다  384

	double LimitAxisAngleUp[MAX_SERVO_MOTOR_COUNT];	//264
	double LimitAxisAngleDown[MAX_SERVO_MOTOR_COUNT];	//264

	int InitPositionBuf[MAX_SERVO_MOTOR_COUNT]; //서보 초기위치를 기록

	double Axis1HightY[MAX_GROUP_COUNT];
	double Axis1HightZ[MAX_GROUP_COUNT];
	double Arm1Length[MAX_GROUP_COUNT];  //1축암기장
	double Arm2ToArm3Hight[MAX_GROUP_COUNT];  //2축에서3축의높이
	double Arm2Length[MAX_GROUP_COUNT];  //2축암기장
	double Arm3Length[MAX_GROUP_COUNT];
	double Arm4Length[MAX_GROUP_COUNT];
	double Arm5Length[MAX_GROUP_COUNT];
	double Arm6Length[MAX_GROUP_COUNT];     //밴딩박스 중앙(힌지)에서 밴딩핀중앙까지의 거리
	double Arm7Length[MAX_GROUP_COUNT];     //밴딩박스 중앙(힌지)에서 밴딩핀중앙까지의 거리
	double Arm2XLength[MAX_GROUP_COUNT];  //프로파일
	double Arm2YLength[MAX_GROUP_COUNT];
	double Arm3XLength[MAX_GROUP_COUNT];  //카본파이프

	double SetupRotateAnguleCwLimit; //로보트 밴딩시 정방향 회전 리미트
	double SetupRotateAnguleCcwLimit; //로보트 밴딩시 역방향 회전 리미트
	double RobotToBendingWorkPositionZDistance[2]; //로보트에서 밴딩 위치까지의 Z축 거리
	double WireSupplyPosition[3]; //공급위치
	double BendingWorkPosition[3]; //밴딩작업위치
	double RollerCuttingWidth; //밴딩롤러 절단폭
	double ToolPositionWhenSupplied;//공급시 툴위치
	double ToolMiddlePosition; //툴 중간위치
	double FingerWidth; //핑거폭
	double SetUpToolPoint[MAX_GROUP_COUNT][3];
	double SetUpToolClampDistance[MAX_GROUP_COUNT]; //보조로보트 핑거에서 핑거안쪽의 클램프까지 거리
	double DistanceBetweenTheRobotBendingToolCenterAndTheFingerCenter; //로봇의 밴딩툴중심에서 핑거중심 사이의 거리
	//double PositionDeviationOfPipeSupplyDeviceAndBendingMachine; //파이프공급장치 및 벤딩머신의 위치편차
	float SupplyMachineData[20][2]; //공급장치 데이타
};
extern struct ParameterData ParameterOD;


extern char AutoRunState;
extern char ErrorMessageDuringOperation[MAX_GROUP_COUNT];  //동작중 에러 메세지
//extern double BendingSpringScale[MAX_GROUP_COUNT];
extern char RunNextToolNo[2];
extern double RunNextRotateAngle[2];
extern char ChuckPositionNo;
extern int LineChange[2]; //보조로보트를 밴딩 위치로 이동할때 다음 라인으로 바뀌었는지 판단
extern int MpgEncoder;
extern char MpgState;
extern char RobotSelectState;
extern int ManualToolNumber;
extern double ManualSpeed;
extern double ManualSpeedOld[MAX_GROUP_COUNT];
extern double ManualRotate;


extern int StepFg[2];  //스텝버턴 눌린상태 기록
extern int AutoState[2]; //0==정지 1==자동  2==스텝  3==MPG   4==자동왈료   5==에러


extern int  DelayTimer[2]; //지연시간 명령일때 사용
extern char RunState[2];  //0==명령이 실행종료  1==명령이 실행중



extern double BendToolPointMem[MAX_GROUP_COUNT][3]; //밴딩툴좌표
extern double BendToolPoint[MAX_GROUP_COUNT][3]; //밴딩툴좌표
extern double AxisControlData[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];  //축제어 각도데이타
extern double ControlSpeed[MAX_GROUP_COUNT];    //속도데이타

extern double RelRotateData[FRB_MAX_LINE];
extern double SerchWireLength[2];


extern double ContinuousInterpolationFeeding[MAX_GROUP_COUNT]; //연속보간제어 피딩데이타버퍼
extern double ContinuousInterpolationAngule[MAX_GROUP_COUNT]; //연속보간제어 회전데이타버퍼
extern double ContinuousInterpolationData[MAX_GROUP_COUNT][CONTINUOUS_INTERPOLATION_BUFFER_COUNT][10]; //연속보간제어 데이타버퍼
extern double ContinuousInterpolationStartAngule[MAX_GROUP_COUNT]; //연속보간제어 밴딩헤드각도
extern double CircleControlData[MAX_GROUP_COUNT][9];  //회전동작용



#define	TOOL_MAX_POSITION	8

extern double RobotCoordinateMoveData[MAX_GROUP_COUNT][3]; //로보트 좌표 이송 데이타
extern double RobotCoordinateAngleData[MAX_GROUP_COUNT][3]; //로보트 좌표 회전 데이타

extern int ControlState[MAX_GROUP_COUNT];  //제어방법
extern char OpControlState[MAX_GROUP_COUNT];


extern char RobotABSync; //로보트 AB 동시동작  //피딩과 회전만 동시동작 가능
extern char RobotOrToolCoordinateControl[MAX_GROUP_COUNT]; //로보트좌표


extern double BendToolAngule[MAX_GROUP_COUNT][3];  // 각도xyz



extern double xyz[XYZR_MAX_DATA][6];
extern double m_EndRotateAngule[BENDING_ROBOT_COUNT]; //끝단각도
extern double m_EndPipeLength[BENDING_ROBOT_COUNT];

extern char RotationFollowStatusWhenBanding[MAX_GROUP_COUNT]; //CMD_BENDF, CMD_BENDF명령에서사용 밴딩시 회전따라가기 상태


extern int FrbLastLine;

struct RtOpenData {
	char Head[256];
	float MainSpeed;
	float XYZSetupSpeed;
	float BandingCoordinateOfTheTool[BENDING_ROBOT_COUNT][BENDING_POINT_COUNT][4];  //0==X좌표(반경)  1==Y좌표  2==Z좌표  3==밴딩홈반경
	//float xBandingCoordinateOfTheTool[BENDING_ROBOT_COUNT][5][4];  //사용안함

	float bbb[30];

	float Data90[2][4]; //90도를 밴딩하고 측정한한 결과를 저장   //3단 86.4   4단 85.46
	float SetupMeasuringAngle[2];

	float m_TotalPipeLength[BENDING_ROBOT_COUNT];
	float TotalPipeLength[BENDING_ROBOT_COUNT];

	float EndRotateAngule[BENDING_ROBOT_COUNT]; //끝단각도
	float EndPipeLength[BENDING_ROBOT_COUNT];

	float XyzWireRotateAngule; //좌표 변환전 x축 회전양
	int FebDataToolLeftRightChangeCount[BENDING_ROBOT_COUNT]; //FRB데이타의 툴좌우변경횟수 //사용안함

	float OrgXyzrt[XYZ_MAX_LINE][5];
	int OrgXyzrtCnt;
	float RobotXyzrt[BENDING_ROBOT_COUNT][XYZ_MAX_LINE / 2][5];
	int RobotXyzrtCnt[BENDING_ROBOT_COUNT];
	int TotalBengingPointCnt;
	int BendingPointCnt[BENDING_ROBOT_COUNT];

	float ClampLength;
	float WireLength;
	float WireDiameter1;
	float WireDiameter2;
	float FingerPositionData[5];
	float xBendingSpringBackP1[BENDING_ROBOT_COUNT];
	float xBendingSpringBackP2[BENDING_ROBOT_COUNT];
	float xBendingSpringBackP3[BENDING_ROBOT_COUNT];
	float xBendingSpringBackP4[BENDING_ROBOT_COUNT];

	//////////////////////////////////삭제///////////////////////////////////////////////////
//	int XYZSerchBendPosition;	//찾을밴딩위치
//	float XYZWireClampPosition;	//선재 클램핑위치
//	float XYZWireMoveData;	//선재이동량
	//////////////////////////////////삭제///////////////////////////////////////////////////

	int XYZRobotTotalBend_position[BENDING_ROBOT_COUNT];	//전체밴딩수

	float SetupFeedAfterBend; //사용안함

	char ClampDownPosition[BENDING_ROBOT_COUNT];
	char ClampPosition[BENDING_ROBOT_COUNT];

	float HeadDistanceWhenChangingTools[BENDING_ROBOT_COUNT]; //툴변경시 헤드 거리

	float DistanceBetweenRobotFingerAndAuxiliaryRobotFinger; //로봇핑거와 보조로봇 핑거사이의 거리

	float StartBendingPoint[BENDING_ROBOT_COUNT][NUMBER_OF_BENDING_TOOL_RADIUS];
	float TakeOutPosition[3];
	char WaitPosition[BENDING_ROBOT_COUNT];
	//float SupplyMachineData[10];

	double SupplySeparationPosition[2]; //공급장치 좌우 이송거리


	double BendStopeServoLeftOpenPosition[2];     //왼쪽 OPEN일때의 스토퍼 위치
	double BendStopeServoLeftClosePositionP1[2];    //왼쪽 CLOSE일때의 스토퍼 위치
	double BendStopeServoLeftClosePositionP3[2];    //왼쪽 CLOSE일때의 스토퍼 위치
	double BendStopeServoLeftClosePositionP5[2];    //왼쪽 CLOSE일때의 스토퍼 위치
	double BendStopeServoLeftClosePositionP7[2];    //왼쪽 CLOSE일때의 스토퍼 위치
	double BendStopeServoRightOpenPosition[2];    //오른쪽 OPEN일때의 스토퍼 위치
	double BendStopeServoRightClosePositionP2[2];   //오른쪽 CLOSE일때의 스토퍼 위치
	double BendStopeServoRightClosePositionP4[2];   //오른쪽 CLOSE일때의 스토퍼 위치
	double BendStopeServoRightClosePositionP6[2];   //오른쪽 CLOSE일때의 스토퍼 위치
	double BendStopeServoRightClosePositionP8[2];   //오른쪽 CLOSE일때의 스토퍼 위치

	double SensorUseState;

	//char AngleMeasurementSelect[2][8];

	double aaa[85];


	char FrbBreakState[BENDING_ROBOT_COUNT][FRB_MAX_LINE];
	char FrbCommand[BENDING_ROBOT_COUNT][FRB_MAX_LINE][4];
	float FrbFeedSpeed[BENDING_ROBOT_COUNT][FRB_MAX_LINE];
	float FrbFeedData[BENDING_ROBOT_COUNT][FRB_MAX_LINE];
	float FrbRotateSpeed[BENDING_ROBOT_COUNT][FRB_MAX_LINE];
	float FrbRotateData[BENDING_ROBOT_COUNT][FRB_MAX_LINE];
	float FrbBendSpeed[BENDING_ROBOT_COUNT][FRB_MAX_LINE];
	float FrbBendData[BENDING_ROBOT_COUNT][FRB_MAX_LINE];
	float FrbBendingCorrection[BENDING_ROBOT_COUNT][FRB_MAX_LINE]; //밴딩 보정값
	float FrbPipeRadius[BENDING_ROBOT_COUNT][FRB_MAX_LINE]; //롤러번호
	float FrbRotateCorrection[BENDING_ROBOT_COUNT][FRB_MAX_LINE]; //회전 보정값


	char FrbInSideRobotSelect[BENDING_ROBOT_COUNT][FRB_MAX_LINE][10];
	int FrbInSideCommand[BENDING_ROBOT_COUNT][FRB_MAX_LINE][10];
	float FrbInSideSpeed[BENDING_ROBOT_COUNT][FRB_MAX_LINE][10];
	float FrbInSideData0[BENDING_ROBOT_COUNT][FRB_MAX_LINE][10];
	float FrbInSideData1[BENDING_ROBOT_COUNT][FRB_MAX_LINE][10];
	float FrbInSideData2[BENDING_ROBOT_COUNT][FRB_MAX_LINE][10];
	float FrbInSideData3[BENDING_ROBOT_COUNT][FRB_MAX_LINE][10];
	float FrbInSideData4[BENDING_ROBOT_COUNT][FRB_MAX_LINE][10];
	float FrbInSideData5[BENDING_ROBOT_COUNT][FRB_MAX_LINE][10];
	float FrbInSideData6[BENDING_ROBOT_COUNT][FRB_MAX_LINE][10];
	float FrbInSideData7[BENDING_ROBOT_COUNT][FRB_MAX_LINE][10];
	float FrbInSideData8[BENDING_ROBOT_COUNT][FRB_MAX_LINE][10];
	float FrbInSideData9[BENDING_ROBOT_COUNT][FRB_MAX_LINE][10];

	float FrbFeedingCorrection[BENDING_ROBOT_COUNT][FRB_MAX_LINE]; //피딩 보정값

	//
	//float StepPosition[4][50][10][3];

};
extern struct RtOpenData RtOD;
//extern struct RtOpenData RtOD_Back;




//복사 붙여넣기용 버퍼
extern char CopyFrbBreakState;
extern char CopyFrbCommand[4];
extern float CopyFrbFeedSpeed;
extern float CopyFrbFeedData;
extern float CopyFrbRotateSpeed;
extern float CopyFrbRotateData;
extern float CopyFrbBendSpeed;
extern float CopyFrbBendData;
extern float CopyFrbBendingCorrection;
extern float CopyFrbRotateCorrection;
extern float CopyFrbFeedingCorrection;
extern float CopyFrbPipeRadius;

extern char CopyFrbInSideRobotSelect[10];
extern int CopyFrbInSideCommand[10];
extern float CopyFrbInSideSpeed[10];
extern float CopyFrbInSideData0[10];
extern float CopyFrbInSideData1[10];
extern float CopyFrbInSideData2[10];
extern float CopyFrbInSideData3[10];
extern float CopyFrbInSideData4[10];
extern float CopyFrbInSideData5[10];
extern float CopyFrbInSideData6[10];
extern float CopyFrbInSideData7[10];
extern float CopyFrbInSideData8[10];
extern float CopyFrbInSideData9[10];


extern double m_FeedDat[2][XYZR_MAX_DATA / 2];
extern double m_RotateDat[2][XYZR_MAX_DATA / 2];
extern double m_BendDat[2][XYZR_MAX_DATA / 2];
extern double m_BendingRadius[2][XYZR_MAX_DATA / 2];
extern double m_PipeRadius[2][XYZR_MAX_DATA / 2];


extern char RobotOpPanelDesignButtonState; //버턴을 클릭한 위치를 기록

extern int MpgServoSelect[MAX_GROUP_COUNT];
extern double AnguleBuf[MAX_GROUP_COUNT];
extern int MaxDataServo[MAX_GROUP_COUNT];
extern double AnguleInterpolationBuf[MAX_GROUP_COUNT][12];
extern double OldEncoderSpeed[MAX_GROUP_COUNT];
extern double TotalEncoderSpeed[MAX_GROUP_COUNT];

extern double BendServoAngleMem[MAX_GROUP_COUNT];
extern char AngleCheckDirection[MAX_GROUP_COUNT];
extern double AngleCheck[MAX_GROUP_COUNT];

extern double RunFeedStartData[MAX_GROUP_COUNT];
extern double RunRotateStartData[MAX_GROUP_COUNT];
extern double RunBendStartData[MAX_GROUP_COUNT];





//servo.c//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// 원호보간제어
extern double ArcLength[MAX_GROUP_COUNT], ArcPx[MAX_GROUP_COUNT], ArcPy[MAX_GROUP_COUNT], ArcRadius[MAX_GROUP_COUNT], ArcStartAngule[MAX_GROUP_COUNT], ArcEndAngule[MAX_GROUP_COUNT], ArcAllAngule[MAX_GROUP_COUNT], ArcLineDist[MAX_GROUP_COUNT], ArcCenter[MAX_GROUP_COUNT], ArcToPointAngule[MAX_GROUP_COUNT], ArcCenterPointAngule[MAX_GROUP_COUNT], ArcXCenterPoint[MAX_GROUP_COUNT], ArcYCenterPoint[MAX_GROUP_COUNT];
extern double ArcPxBuf[MAX_GROUP_COUNT], ArcPyBuf[MAX_GROUP_COUNT], ArcPxBufNew[MAX_GROUP_COUNT], ArcPyBufNew[MAX_GROUP_COUNT], ArcPxBufOld[MAX_GROUP_COUNT], ArcPyBufOld[MAX_GROUP_COUNT];
extern char ArcCw[MAX_GROUP_COUNT];

//서보 콘트롤 버퍼
extern double CmdXYPost;  //기준시간속도
extern double CmdObjectPulse[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];		//목표거리
//extern double CmdRatedRpm[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];		//정격속도 rpm
//extern double CmdMotorEncoder[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];	//모터 엔코더 수
//extern double CmdStartSpeedPps[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];	//시작속도
//extern double CmdAccellTime[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];		//가속시간  //Accell은 정격속도까지 도달하는 시간이다
//extern double CmdDecellTime[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];		//감속시간  //Decell은 정격속도까지 도달하는 시간이다
extern double CmdObjectSpeedPps[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];		//목표속도

extern char AccellDecllState[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];         //가감속 상태   //0==STOP_STATE 1==ACCELL_STATE 2==SPEED_DOWN_STATE 3==CONTINUITY_STATE 4==DECELL_STATE
extern char ServoStopCommand[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];         //정지상태      //0==NON_STOP 1==SLOW_STOP   2==EMERGENCY_STOP
extern char DirectionOfRotation[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];      //회전방향      //0 = 정방향  1 = 역방향

//extern unsigned char HomeExeCmd[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];                       //홈실행명령
//extern unsigned char HomeExeState[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];                     //홈실행상태

extern double HoganScale[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern double CoordinateHoganScale[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];

//마스타 연산 버퍼
extern double MasterRadius[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern double MasterCurveHeight[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern double MasterCurveTime[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];

//연산 버퍼
extern double RatedSpeed1ms[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];  //정격속도 pulse/1ms
//MotorEncoderRate는 RPM을 1ms의 속도로 환산할때 속도를 빠르게 하기위해서 미리 연산을 해두는 버퍼이다
//(MotorEncoderRate[servo]  =  CmdMotorEncoder[servo] / 60000)    524288 / 60000
// RatedSpeed1ms[servo] = MotorEncoderRate[servo] * CmdRatedRpm[servo];
extern double MotorEncoderRate[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern double StartSpeed1ms[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];  //시작속도 pulse/1ms
extern double ObSpeed1ms[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];		//목표속도 pulse/1ms
extern double AccellRatio[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern double DecellRatio[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern double ExcObjectSpeed[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern long ConstantTime[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];  //등속정수시간

extern double NowSpeed[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];  //현재속도의 값을 저장한다
extern double ObjectSpeedBuf[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern double OldObjectSpeedBuf[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern double TotalPulseOut[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern double TotalPulseOutBuf[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern double ChangeSpeed[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
//extern double InitBuf[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern short ProFileState[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern long ProFileTimeCount[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];

extern double AccellRadius[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern long AccellCurveHeight[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern long AccellCurveTime[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern long AccellLinerTime[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern double AccellIncreaseInHeight[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern double AccellSpeedScale[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];

extern double DecellRadius[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern long DecellCurveHeight[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern long DecellCurveTime[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern long DecellLinerTime[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern double DecellIncreaseInHeight[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern double DecellSpeedScale[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern double DecellArea[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];

extern double TotalPulseOut0[MAX_GROUP_COUNT];
extern double TotalPulseOut1[MAX_GROUP_COUNT];
extern double TotalPulseOut2[MAX_GROUP_COUNT];
extern double TotalPulseOut3[MAX_GROUP_COUNT];
extern double TotalPulseOut4[MAX_GROUP_COUNT];
extern double TotalPulseOut5[MAX_GROUP_COUNT];
extern double TotalPulseOut6[MAX_GROUP_COUNT];

//이더캣 통신 버퍼
extern double ServoCountWr[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];
extern double ServoCountWrBuf[MAX_GROUP_COUNT][GROUP_SERVO_COUNT_BUF];



//robot.c//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//extern double Axis1HightY[MAX_GROUP_COUNT];
//extern double Axis1HightZ[MAX_GROUP_COUNT];
//extern double Arm1Length[MAX_GROUP_COUNT];  //1축암기장
//extern double Arm2ToArm3Hight[MAX_GROUP_COUNT];  //2축에서3축의높이
extern double Arm2ToArm3Distance[MAX_GROUP_COUNT];  //2축에서3축의거리
//extern double Arm2Length[MAX_GROUP_COUNT];  //2축암기장
//extern double Arm3Length[MAX_GROUP_COUNT];
extern double Axis2ToAxis3InitAngle[MAX_GROUP_COUNT];
//extern double Arm5Length[MAX_GROUP_COUNT];
//extern double Arm6Length[MAX_GROUP_COUNT];     //밴딩박스 중앙(힌지)에서 밴딩핀중앙까지의 거리
//extern double Arm7Length[MAX_GROUP_COUNT];     //밴딩박스 중앙(힌지)에서 밴딩핀중앙까지의 거리
//extern double Arm3Width[MAX_GROUP_COUNT];

//extern double Arm2XLength[MAX_GROUP_COUNT];  //프로파일
//extern double Arm2YLength[MAX_GROUP_COUNT];
extern double Arm2Arm3XYAngle[MAX_GROUP_COUNT];
//extern double Arm3XLength[MAX_GROUP_COUNT];  //카본파이프

extern double Axis4ToAxis6DiagonalLen[MAX_GROUP_COUNT]; //4축과 6축이 90도를 이룰때 대각선 기장을 미리 연산한다
extern double AxisAngle[MAX_GROUP_COUNT][GROUP_SERVO_COUNT];


//extern double LimitAxisAngleUp[MAX_SERVO_MOTOR_COUNT];
//extern double LimitAxisAngleDown[MAX_SERVO_MOTOR_COUNT];
extern double ServoScale[MAX_SERVO_MOTOR_COUNT];
//extern double InitPositionBuf[MAX_SERVO_MOTOR_COUNT]; //서보 초기위치를 기록

extern double Axis1Point[MAX_GROUP_COUNT][3];
extern double Axis2Point[MAX_GROUP_COUNT][3];
extern double Axis3Point[MAX_GROUP_COUNT][3];
extern double Axis4Point[MAX_GROUP_COUNT][3];
extern double Axis5Point[MAX_GROUP_COUNT][3];
extern double Axis6Point[MAX_GROUP_COUNT][3];
extern double Axis7Point[MAX_GROUP_COUNT][3];
extern double Axis8Point[MAX_GROUP_COUNT][3];
extern double Axis9Point[MAX_GROUP_COUNT][3];

extern double AuxiliaryRobotFingerPoint[MAX_GROUP_COUNT][3];


extern double Axis5ToAxis2Point[3];	//5번축 기준으로 2번축과거리를 계산한다
extern double Axis5ToAxis4Point[3];	//5번축 기준으로 4번축과거리를 계산한다
extern double Axis5ToAxis6Point[3];	//5번축 기준으로 6번축과거리를 계산한다
extern double Axis5ToAxis7Point[3];	//5번축 기준으로 7번축의 거리를 계산한다

extern double ToolCoordinateAngle[MAX_GROUP_COUNT][3];
extern double ToolCoordinateMove[MAX_GROUP_COUNT][3];
extern double RobotCoordinateAngle[MAX_GROUP_COUNT][3];
extern double RobotCoordinateMove[MAX_GROUP_COUNT][3];

extern double ContinuousInterpolationDatNew[MAX_GROUP_COUNT][3];

extern double Axis5ToAxis2Distance; //5축에서2축까지의 사선거리
extern double Axis2Axis5LineToArm2Angle; //Arm3Length 이변의 앞에있는각을 구함
extern double BaseToAxis5Angle; //바닦면과 5축핀의 사선 각도
extern double Arm2ToArm3Angle; //2축암과 3축암 사이의각도

extern char BandRadiusPositionFindState[BENDING_ROBOT_COUNT]; //밴딩롤러 반경의 위치를 찾을때
extern char WorkTogether; //로보트 A B 같이동작
extern char MovementrDirection; //로보트 A B 동작방향
//extern char BendAndRoller;
extern int EncoderStartData[MAX_GROUP_COUNT];

extern double WireLen;
//extern double AuxiliaryRobotWirePoint[MAX_GROUP_COUNT][2][3];

extern char AuxiliaryRobotFingerState[MAX_GROUP_COUNT]; //0일때 핑거의 클램프 1일때 핑거의 롤러위치
extern double AuxiliaryRobotMove[MAX_GROUP_COUNT]; //CMD_MSBP 에서 보조로보트 이동일때
extern double AuxiliaryRobotMoveScale[MAX_GROUP_COUNT];
extern double FeedingLikeABandingRobot[MAX_GROUP_COUNT]; // //CMD_ARTRM 에서 밴딩로보트와 같이 피딩
extern double FeedingLikeABandingRobotScale[MAX_GROUP_COUNT]; // //CMD_ARTRM 에서 밴딩로보트와 같이 피딩
extern double AuxiliaryRobotFeed[MAX_GROUP_COUNT]; // //CMD_ARTRM 에서 보조로보트 이동일때
extern double AuxiliaryRobotFeedScale[MAX_GROUP_COUNT]; // //CMD_ARTRM 에서 보조로보트 이동일때
extern double AuxiliaryRobotFeedingWhenChangingTools[MAX_GROUP_COUNT]; //CMD_CBP 에서 툴변경시 보조로보트 피딩
extern double AuxiliaryRobotFeedingWhenChangingToolsScale[MAX_GROUP_COUNT]; //CMD_CBP 에서 툴변경시 보조로보트 피딩

extern double AuxiliaryRobotFeedingWhenBending[MAX_GROUP_COUNT]; //밴딩중 피딩양만큼 보조로보트도 이동한다
extern double AuxiliaryRobotFeedingWhenBendingScale[MAX_GROUP_COUNT]; //밴딩중 피딩양만큼 보조로보트도 이동한다
extern double AuxiliaryRobotRotationWhenBendingScale[MAX_GROUP_COUNT]; //밴딩중 보조로보트의 Z축 회전이 있을때 보조로보트의 회전연산

extern char FeedingOperationStatusWithOpponentRobot[MAX_GROUP_COUNT]; //상대로봇과 함께 피딩 동작상태
extern char RotateingOperationStatusWithOpponentRobot[MAX_GROUP_COUNT]; //상대로봇과 함께 회전 동작상태
extern char OperatesWithAuxiliaryRobot[MAX_GROUP_COUNT]; //보조로봇과 함께 동작
extern char OperatesWithOpponentAuxiliaryRobot[MAX_GROUP_COUNT]; //상대보조로봇과 함께 동작

extern char AssistantRobotOperationStatus[MAX_GROUP_COUNT]; //사용자 좌표이동 명령에서 보조로봇 동작상태
extern double UserCoordinatesRobotRotate[BENDING_ROBOT_COUNT];  //사용자 좌표이동 명령에서 로봇회전

//extern char AuxiliaryRobotUse[MAX_GROUP_COUNT]; //보조로봇 사용상태
//extern char WhenTheRobotBendsAuxiliaryRobotSynchronousOperationStatus[MAX_GROUP_COUNT]; //로보트가 밴딩할때 보조로보트 동기동작
extern char AuxiliaryRobotFeedingStatusWhenTheRobotIsFeedingDuringBanding[MAX_GROUP_COUNT]; //밴딩중 로보트가 피딩할때 보조로보트 피딩상태

extern char FirstCommand_CMD_CBP[MAX_GROUP_COUNT]; //CMD_CBP을 첫음 사용일때

extern char RelativeRobotMovementIn_CMD_FEED_Command[MAX_GROUP_COUNT]; //CMD_FEED 에서  상대로보트 피딩
extern char AuxiliaryRobotMovementIn_CMD_FEED_Command[MAX_GROUP_COUNT]; //CMD_FEED 에서  보조로보트피딩
extern char AuxiliaryRelativeRobotMovementIn_CMD_FEED_Command[MAX_GROUP_COUNT]; //CMD_FEED 에서  상대보조로보트피딩

extern char OnlyAuxiliaryRobotFeedingMoves[MAX_GROUP_COUNT]; //CMD_ARFEED 보조로봇의 핑거는 이동하지 않고 피딩만 이동
extern char RelativeAuxiliaryRobotMovementIn_CMD_ARFEED_command[MAX_GROUP_COUNT]; //CMD_ARFEED 명령에서 상대 보조 로봇 이동
//extern char RobotX_AisxRotationIn_CMD_TAKE_OUT_Command[MAX_GROUP_COUNT]; //CMD_TAKE_OUT 에서  로보트X축회전

extern double BendServoLeftPosition[2];
extern double BendServoRightPosition[2];
extern double BendRollerServoLeftPosition[2];
extern double BendRollerServoRightPosition[2];

extern double BendServoStartPosition[2];
extern double BendServoEndPosition[2];

extern double BendServoMoveData[2];
extern double BendStopeServoMoveData[2];
extern double BendRollerServoMoveData[2];

extern char ClampControl[2];
extern double ClampMoveData[2];

extern short GroupServo[MAX_GROUP_COUNT][GROUP_SERVO_COUNT];
extern short TotalSlaveCount;
extern short SlaveServoMotor;



extern double TAccTime[MAX_GROUP_COUNT];
extern double TDecTime[MAX_GROUP_COUNT];


extern char GroupMoveState[2][5];
extern char GroupMoveFeedState[2][5];
extern char GroupMoveStateMem[2][2][5];
extern char GroupMoveFeedStateMem[2][2][5];

extern char StartComparison[2];

extern double OldBendToolPoint[2][3];

extern float BendDataMem[2];
extern float testbuf[30];
extern float SaveAisxbuf[2][5][7];
extern float OpenAisxbuf[2][5][7];

//전원을 처음 투입되었을때나 프로그램이 변경 되었을때나 프로그램을 pc로부터 다운 받았을때 mpg로 한싸이클 동작 이후부터 자동동작이 되게한다
//처음 동작할때 모터의 위치를 저장하여  다음부터 모터의 위치를 저장된것과 비교한다
extern char PositionCompState;
extern int FrbLineMem[2][2];
extern int InsideLineMem[2][2];

extern char GraphicStart;
extern int GraphicCnt;
//extern float GraphicData[3][1000];

extern double OldNowAxisAngle[MAX_SERVO_MOTOR_COUNT];
extern int MpgRunState[2];

extern char ServoErrorGroup;
extern char ServoErrorNumber;


extern double LimiitErrorBuf[MAX_GROUP_COUNT][MAX_SERVO_MOTOR_COUNT][3];

extern int CycleTimeMin, CycleTimeSec;
extern int CycleStartTime, CycleEndTime;
extern int CycleTime;

extern float MpgSpeed, MpgSpeedOld, CurrentSpeed, MpgSpeedDistance;
extern int MpgEncoderOld;
extern int MpgCw, MpgCcw;

extern char WorkCountIncreases; //작업카운터 1증가
extern char WorkCompleteAlarm;


extern double RotationAngleWhenBendingRobotMovesToThePipePosition[4]; //밴딩로봇 파이프 위치로 이동시 회전각도
extern char RotationAngleWhenBendingRobotMovesToThePipePositionState[4]; //밴딩로봇 파이프 위치로 이동시 회전각도 상태

extern char TakeOutSensorCheckState;

extern int ProgramPassWordTimer;
extern int ParameterPassWordTimer;

extern double tspeed;

extern char BendingToolGraphicDispState;
extern char SupplyAreaSensorStop;



#endif /* SRC_USER_KMAIN_H_ */

/*
pc와 비교할것

extern double InitPositionBuf[MAX_SERVO_MOTOR_COUNT]; //서보 초기위치를 기록
char MovementrDirection; //로보트 A B 동작방향
char BendAndRoller;
char GroupMoveFeedState[2][5];
char GroupMoveFeedStateMem[2][2][5];
char StartComparison[2] = {0, 0};
 *
 * */





/*
 * #include <machine.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <float.h>
#include <math.h>
#include "iodefine.h"
#include "main.h"






void Tx(char Command ,int Data){
    char i=0,Count=9;
    char CCommand=0;
    int DData=0;

    if((Command==WRITE_CONFIG)||(Command==READ_CONFIG))
        Count=8;
    DS1620CLK=1;
    DS1620DQ=1;
    DS1620RST=1;
    Delay(WAIT);

    for(i=0;i<8;i++){
        DS1620CLK=0;
        CCommand=Command;
        if(((CCommand>>i)&0x1)==1)	DS1620DQ=1;
        else                        DS1620DQ=0;
        Delay(WAIT);
        DS1620CLK=1;
        Delay(WAIT);
    }
    if((Command!=START_CONVERT)&&(Command!=STOP_CONVERT)){
        for(i=0;i<Count;i++){
            DS1620CLK=0;
            DData=Data;
            if(((DData>>i)&0x1)==1)  DS1620DQ=1;
            else                     DS1620DQ=0;
            Delay(WAIT);
            DS1620CLK=1;
            Delay(WAIT);
        }
    }
    Delay(WAIT);
    DS1620RST=0;
    DS1620CLK=1;
    DS1620DQ=1;
}
int Rx(char Command){
    char i=0,Count=9;
    char CCommand=0;
    int Data=0,DData=0;

    if((Command==WRITE_CONFIG)||(Command==READ_CONFIG))
        Count=8;
    DS1620CLK=1;
    DS1620DQ=1;
    DS1620RST=1;
    Delay(WAIT);

    for(i=0;i<8;i++){
        DS1620CLK=0;
        CCommand=Command;
        if(((CCommand>>i)&0x1)==1)   DS1620DQ=1;
        else                         DS1620DQ=0;
        Delay(WAIT);
        DS1620CLK=1;
        Delay(WAIT);
    }
    PADDR=0xdc; //  data read
    for(i=0;i<Count;i++){
        DS1620CLK=0;
        Delay(WAIT);

        if(DS1620DQ & 0x01)    DData=1;
        else                   DData=0;
        Data=Data|(DData<<i);

        DS1620CLK=1;
        Delay(WAIT);
    }
    PADDR=0xfc; //  data write    0000 0000

    Delay(WAIT);
    DS1620RST=0;
    DS1620CLK=1;
    DS1620DQ=1;
    return(Data);
}

void InitTemperature(void){
    int Mem;

    Tx(WRITE_CONFIG,0x0a);
    while(1){
        Mem=Rx(READ_CONFIG);
        if((Mem&0x10)==0)      break;
    }
    Tx(WRITE_TH,0xf0);
    while(1){
        Mem=Rx(READ_CONFIG);
        if((Mem&0x10)==0)      break;
    }
    Tx(WRITE_TL,0x1ce);

    DS1620RST=0;
    DS1620CLK=1;
    DS1620DQ=1;
    Delay(WAIT*20);
}

- 161.7977 +   160.89257
 */

