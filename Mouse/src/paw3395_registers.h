//PAW3395 Register Definitions
#ifndef PAW3395_REGISTERS_H_
#define PAW3395_REGISTERS_H_

//Registers
#define PAW3395_REG_PRODUCT_ID      0x00
#define PAW3395_REG_REVISION_ID     0x01
#define PAW3395_REG_MOTION          0x02
#define PAW3395_REG_DELTA_X_L       0x03
#define PAW3395_REG_DELTA_X_H       0x04
#define PAW3395_REG_DELTA_Y_L       0x05
#define PAW3395_REG_DELTA_Y_H       0x06
#define PAW3395_REG_SQUAL           0x07
#define PAW3395_REG_RAWDATA_SUM     0x08
#define PAW3395_REG_MAX_RAWDATA     0x09
#define PAW3395_REG_MIN_RAWDATA     0x0A
#define PAW3395_REG_SHUTTER_LOWER   0x0B
#define PAW3395_REG_SHUTTER_UPPER   0x0C
#define PAW3395_REG_OBSERVATION     0x15
#define PAW3395_REG_MOTION_BURST    0x16
#define PAW3395_REG_POWER_UP_RESET  0x3A
#define PAW3395_REG_SHUTDOWN        0x3B
#define PAW3395_REG_PERFORMANCE     0x40
#define PAW3395_REG_SET_RESOLUTION  0x47
#define PAW3395_REG_RES_X_L         0x48
#define PAW3395_REG_RES_X_H         0x49
#define PAW3395_REG_RES_Y_L         0x4A
#define PAW3395_REG_RES_Y_H         0x4B
#define PAW3395_REG_ANGLE_SNAP      0x56
#define PAW3395_REG_RAWDATA_OUTPUT  0x58
#define PAW3395_REG_RAWDATA_STATUS  0x59
#define PAW3395_REG_RIPPLE_CONTROL  0x5A
#define PAW3395_REG_AXIS_CONTROL    0x5B
#define PAW3395_REG_MOTION_CTRL     0x5C
#define PAW3395_REG_INV_PRODUCT_ID  0x5F
#define PAW3395_REG_RUN_DOWNSHIFT   0x77
#define PAW3395_REG_REST1_PERIOD    0x78
#define PAW3395_REG_REST1_DOWNSHIFT 0x79
#define PAW3395_REG_REST2_PERIOD    0x7A
#define PAW3395_REG_REST2_DOWNSHIFT 0x7B
#define PAW3395_REG_REST3_PERIOD    0x7C
#define PAW3395_REG_RUN_DOWNSHIFT_MULT  0x7D
#define PAW3395_REG_REST_DOWNSHIFT_MULT 0x7E

//Motion Burst
#define PAW3395_MAX_BURST_SIZE 12
#define PAW3395_BURST_SIZE 6
#define PAW3395_DX_POS 2
#define PAW3395_DY_POS 4

//Timings
#define T_NCS_SCLK	    1			/* 120 ns */
#define T_SRX		   (2 - T_NCS_SCLK)	/* 2 us */
#define T_SCLK_NCS_WR  (1 - T_NCS_SCLK)	/* 1 us */
#define T_SWX		   (5 - T_SCLK_NCS_WR)	/* 5 us */
#define T_SRAD		    2			/* 2 us */
#define T_BEXIT		    1			/* 500 ns */

#define SPI_WRITE_BIT BIT(7)

#include <stdint.h>
//Power-up initialization register setting
struct paw3395_reg_value {
    uint8_t reg;
    uint8_t value;
};

extern struct paw3395_reg_value power_up[];

enum mode {
    HIGH_PERFORMACE,
    LOW_POWER,
    OFFICE
};

extern struct paw3395_reg_value mode_hp[];

extern struct paw3395_reg_value mode_lp[];

extern struct paw3395_reg_value mode_office[];

#endif /* PAW3395_REGISTERS_H_ */