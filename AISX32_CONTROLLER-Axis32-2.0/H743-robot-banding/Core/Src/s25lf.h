




#define S25_PARAMETER   0
#define S25_DATA1       1
#define S25_DATA2       2



 

typedef unsigned char uint8_t;


extern void S25_SFlashInit(void);
extern unsigned int S25_Stat(char sel);
extern void S25_waitforit(char sel);
extern void S25_write_enable(char sel);
extern void S25_erase_4k(unsigned long loc, char sel);
extern void S25_erase_64k(unsigned long loc, char sel);
extern void S25_erase_all(char sel);
extern void S25_read(unsigned long loc, uint8_t* array, unsigned long length, char sel);
extern void S25_write(unsigned long loc, uint8_t* array, unsigned long length, char sel);
extern void S25_write_reg(unsigned char w, char sel);
extern void S25_read_info(unsigned char *pBuf, char sel);
extern void S25_res_protect(char sel);

