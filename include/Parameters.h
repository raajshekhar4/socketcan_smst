#if !defined(PARAMETERS_H_)
#define PARAMETERS_H_

#include "IQmathLib.h"
#include "DSP2803x_Device.h"

#define DEFAULT_EXAMPLE_1			_IQ24(2.0F)
#define MAX_EXAMPLE_1				_IQ24(4.0F)
#define MIN_EXAMPLE_1				_IQ24(1.0F)

#define DEFAULT_EXAMPLE_2			        (10L)
#define MAX_EXAMPLE_2				        (12L)
#define MIN_EXAMPLE_2				         (8L)

#define DEFAULT_SET_POINT1                  _IQ24(0.0)      // 0 �C, PU = 100 �C
#define MAX_SET_POINT1                      _IQ24(1.0)      // 100 �C, PU = 100 �C
#define MIN_SET_POINT1                      _IQ24(-1.0)     // -100 �C, PU = 100 �C

#define DEFAULT_SET_POINT2                  _IQ24(0.0)      // 0 �C, PU = 100 �C
#define MAX_SET_POINT2                      _IQ24(1.0)      // 100 �C, PU = 100 �C
#define MIN_SET_POINT2                      _IQ24(-1.0)     // -100 �C, PU = 100 �C

#define DEFAULT_SET_POINT3                  _IQ24(0.0)      // 0 �C, PU = 100 �C
#define MAX_SET_POINT3                      _IQ24(1.0)      // 100 �C, PU = 100 �C
#define MIN_SET_POINT3                      _IQ24(-1.0)     // -100 �C, PU = 100 �C

#define DEFAULT_HIGH_PRESSURE_LIMIT        _IQ24(0.2F)	    // 20 bar, PU = 100 bar
#define MAX_HIGH_PRESSURE_LIMIT            _IQ24(0.35F)    	// 35 bar, PU = 100 bar
#define MIN_HIGH_PRESSURE_LIMIT            _IQ24(0.0F)     	// 0 bar

#define DEFAULT_HIGH_PRESSURE_LIMIT_DELTA1   _IQ24(0.01F)    // 1 bar, PU = 100 bar
#define MAX_HIGH_PRESSURE_LIMIT_DELTA1       _IQ24(0.1F)     // 10 bar, PU = 100 bar
#define MIN_HIGH_PRESSURE_LIMIT_DELTA1       _IQ24(0.0F)     // 0 bar

#define DEFAULT_HIGH_PRESSURE_LIMIT_DELTA2   _IQ24(0.02F)    // 2 bar, PU = 100 bar
#define MAX_HIGH_PRESSURE_LIMIT_DELTA2       _IQ24(0.1F)     // 10 bar, PU = 100 bar
#define MIN_HIGH_PRESSURE_LIMIT_DELTA2       _IQ24(0.0F)     // 0 bar

#define DEFAULT_LOW_SUCTION_PRESSURE_LIMIT   _IQ24(0.002)    // 0.2 bar, PU = 100 bar
#define MAX_LOW_SUCTION_PRESSURE_LIMIT       _IQ24(0.1)      // 10 bar, PU = 100 bar
#define MIN_LOW_SUCTION_PRESSURE_LIMIT       _IQ24(0.0)      // 0 bar, PU = 100 bar

#define DEFAULT_LOW_SUCTION_PRESSURE_DELTA1   _IQ24(0.001)    // 0.1 bar, PU = 100 bar
#define MAX_LOW_SUCTION_PRESSURE_DELTA1       _IQ24(0.1)      // 10 bar, PU = 100 bar
#define MIN_LOW_SUCTION_PRESSURE_DELTA1       _IQ24(0.0)      // 0 bar, PU = 100 bar

#define DEFAULT_LOW_SUCTION_PRESSURE_DELTA2   _IQ24(0.0)      // 0 bar, PU = 100 bar
#define MAX_LOW_SUCTION_PRESSURE_DELTA2       _IQ24(0.1)      // 10 bar, PU = 100 bar
#define MIN_LOW_SUCTION_PRESSURE_DELTA2       _IQ24(0.0)      // 0 bar, PU = 100 bar

#define DEFAULT_MIN_PRESSURE_DIFFERENCE_1   (_IQ24(0.005F))     // 0.5 bar, PU = 100 bar
#define MAX_MIN_PRESSURE_DIFFERENCE_1       (_IQ24(0.1F))       // 10 bar, PU = 100 bar
#define MIN_MIN_PRESSURE_DIFFERENCE_1       (_IQ24(0.0F))       // 0 bar, PU = 100 bar

#define DEFAULT_MIN_PRESSURE_DIFFERENCE_2   (_IQ24(0.035F))      // 3.5 bar, PU = 100 bar
#define MAX_MIN_PRESSURE_DIFFERENCE_2       (_IQ24(0.1F))       // 10 bar, PU = 100 bar
#define MIN_MIN_PRESSURE_DIFFERENCE_2       (_IQ24(0.0F))       // 0 bar, PU = 100 bar


#define DEFAULT_COMPRESSOR_MAX_SPEED            (120)                 // rps
#define MAX_COMPRESSOR_MAX_SPEED                (120)                 // rps
#define MIN_COMPRESSOR_MAX_SPEED                 (0)                  // rps

#define DEFAULT_COMPRESSOR_50_RPS_SPEED          (50)                 // rps
#define MAX_COMPRESSOR_50_RPS_SPEED              (50)                 // rps
#define MIN_COMPRESSOR_50_RPS_SPEED               (0)                 // rps

#define DEFAULT_COMPRESSOR_SPEED_STEPUP           (1)                 // rps
#define MAX_COMPRESSOR_SPEED_STEPUP               (100)               // rps
#define MIN_COMPRESSOR_SPEED_STEPUP               (0)                 // rps COMPRESSOR_SPEED_STEPDOWN

#define DEFAULT_COMPRESSOR_SPEED_STEPDOWN         (1)                 // rps
#define MAX_COMPRESSOR_SPEED_STEPDOWN             (100)               // rps
#define MIN_COMPRESSOR_SPEED_STEPDOWN             (0)                 // rps

#define DEFAULT_OPERATION_MODE_SELECTOR           (_IQ24(-0.05))       // -5 �C, PU = 100 �C
#define MAX_OPERATION_MODE_SELECTOR               (_IQ24(0.5F))        //  50 �C, PU = 50 �C
#define MIN_OPERATION_MODE_SELECTOR               (_IQ24(-0.25F))      // -25 �C , PU = 100 �C

#define DEFAULT_cool_mod_delta_t     (_IQ24(0.015))       // 0.3 �C, PU = 100 �C
#define MAX_cool_mod_delta_t         (_IQ24(0.1F))       // 10 �C, PU = 100 bar
#define MIN_cool_mod_delta_t         (_IQ24(0.0F))       // 0 �C, PU = 100 bar

#define DEFAULT_mod_off_delta_t     (_IQ24(0.003))       // 0.5 �C, PU = 100 �C
#define MAX_mod_off_delta_t         (_IQ24(0.1F))       // 10 �C, PU = 100 bar
#define MIN_mod_off_delta_t         (_IQ24(0.0F))       // 0 �C, PU = 100 bar

#define DEFAULT_off_heating_delta_t      (_IQ24(0.005))        // 0.3 �C, PU = 100 �C
#define MAX_off_heating_delta_t          (_IQ24(0.1F))        // 10 �C, PU = 100 bar
#define MIN_off_heating_delta_t          (_IQ24(0.0F))        // 0 �C, PU = 100 bar

#define DEFAULT_off_mod_delta_t_1      (_IQ24(0.03))       // 5 �C, PU = 100 �C
#define MAX_off_mod_delta_t_1          (_IQ24(0.1F))       // 10 �C, PU = 100 bar
#define MIN_off_mod_delta_t_1          (_IQ24(0.0F))       // 0 �C, PU = 100 bar

#define DEFAULT_off_mod_delta_t_2     (_IQ24(0.01))        // 5 �C, PU = 100 �C
#define MAX_off_mod_delta_t_2         (_IQ24(0.1F))       // 10 �C, PU = 100 bar
#define MIN_off_mod_delta_t_2         (_IQ24(0.0F))       // 0 �C, PU = 100 bar

#define DEFAULT_mod_cool_delta_t     (_IQ24(0.050))       // 0.5 �C, PU = 100 �C
#define MAX_mod_cool_delta_t         (_IQ24(0.1F))       // 10 �C, PU = 100 bar
#define MIN_mod_cool_delta_t         (_IQ24(0.0F))       // 0 �C, PU = 100 bar

#define DEFAULT_MOD_OFF_TIME	      (10)       	   	// minuti
#define MAX_MOD_OFF_TIME     	      (60) 			    // minuti
#define MIN_MOD_OFF_TIME	          (0)	       		// minuti

#define DEFAULT_OFF_HEAT_TIME	      (20)       	   	// minuti
#define MAX_OFF_HEAT_TIME     	      (60) 			    // minuti
#define MIN_OFF_HEAT_TIME	          (0)	       		// minuti

//#define DEFAULT_VBUS_LIMIT_0             (_IQ24(5.60))         // 560 V, PU = 100
//#define MAX_VBUS_LIMIT_0                 (_IQ24(6.20F))        // 620 V, PU = 100
//#define MIN_VBUS_LIMIT_0                 (_IQ24(5.30F))        // 530 V, PU = 100
//
//#define DEFAULT_VBUS_LIMIT_1             (_IQ24(5.70))        // 570 V, PU = 100
//#define MAX_VBUS_LIMIT_1                 (_IQ24(6.20F))       // 620 V, PU = 100
//#define MIN_VBUS_LIMIT_1                 (_IQ24(5.30F))       // 530 V, PU = 100

#define DEFAULT_FAN_COND_MAX_SPEED_DOWN     (60)		        // 60%
#define MAX_FAN_COND_MAX_SPEED_DOWN         (100)        		// 100%
#define MIN_FAN_COND_MAX_SPEED_DOWN         (0)        		// 0%

#define DEFAULT_FAN_COND_MAX_SPEED_UP     (60)		        // 60%
#define MAX_FAN_COND_MAX_SPEED_UP         (100)        		// 100%
#define MIN_FAN_COND_MAX_SPEED_UP         (0)        		// 0%

#define DEFAULT_OFF_MOD_TIME             (10)         		// minuti
#define MAX_OFF_MOD_TIME                 (60)        		// minuti
#define MIN_OFF_MOD_TIME                 (0)        		// minuti

#define DEFAULT_POWER_COMP_MAX          (10000)           	// W
#define MAX_POWER_COMP_MAX          	(11000)         	// W
#define MIN_POWER_COMP_MAX	            (5000)   			//  W

#define DEFAULT_COMPRESSOR_MAX_ACCELERATION			(2)                 // rps
#define MAX_COMPRESSOR_MAX_ACCELERATION				(100)               // rps
#define MIN_COMPRESSOR_MAX_ACCELERATION				(0)                 // rps

#define DEFAULT_COMPRESSOR_MAX_DECELERATION			(2)                 // rps
#define MAX_COMPRESSOR_MAX_DECELERATION				(100)               // rps
#define MIN_COMPRESSOR_MAX_DECELERATION				(0)                 // rps

#define DEFAULT_KP_THERMO_REGULATION				(_IQ24(10.F))
#define MAX_KP_THERMO_REGULATION					(_IQ24(125.0F))
#define MIN_KP_THERMO_REGULATION					(_IQ24(0.0F))

#define DEFAULT_KI_THERMO_REGULATION				(_IQ24(1.0F))
#define MAX_KI_THERMO_REGULATION					(_IQ24(6.0F))
#define MIN_KI_THERMO_REGULATION					(_IQ24(0.0F))

#define DEFAULT_KD_THERMO_REGULATION				(_IQ24(0.0F))
#define MAX_KD_THERMO_REGULATION					(_IQ24(6.0F))
#define MIN_KD_THERMO_REGULATION					(_IQ24(0.0F))

//#define DEFAULT_KP_HEATER_REGULATION                (_IQ24(100.F))
//#define MAX_KP_HEATER_REGULATION                    (_IQ24(125.0F))
//#define MIN_KP_HEATER_REGULATION                    (_IQ24(0.0F))
//
//#define DEFAULT_KI_HEATER_REGULATION                (_IQ24(1.0F))
//#define MAX_KI_HEATER_REGULATION                    (_IQ24(6.0F))
//#define MIN_KI_HEATER_REGULATION                    (_IQ24(0.0F))
//
//#define DEFAULT_KD_HEATER_REGULATION                (_IQ24(0.0F))
//#define MAX_KD_HEATER_REGULATION                    (_IQ24(6.0F))
//#define MIN_KD_HEATER_REGULATION                    (_IQ24(0.0F))

#define DEFAULT_CONVERTER_TEMPERATURE_THR0			(_IQ24(0.75F))		// 70 �C, PU = 100 �C
#define MAX_CONVERTER_TEMPERATURE_THR0				(_IQ24(1.2F))		// 120 �C, PU = 100 �C
#define MIN_CONVERTER_TEMPERATURE_THR0				(_IQ24(0.0F))		// 0 �C, PU = 100 �C

#define DEFAULT_CONVERTER_TEMPERATURE_THR1			(_IQ24(0.77F))		// 75 �C, PU = 100 �C
#define MAX_CONVERTER_TEMPERATURE_THR1				(_IQ24(1.2F))		// 120 �C, PU = 100 �C
#define MIN_CONVERTER_TEMPERATURE_THR1				(_IQ24(0.0F))		// 0 �C, PU = 100 �C

#define DEFAULT_CONVERTER_TEMPERATURE_THR2			(_IQ24(0.8F))		// 80 �C, PU = 100 �C
#define MAX_CONVERTER_TEMPERATURE_THR2				(_IQ24(1.2F))		// 120 �C, PU = 100 �C
#define MIN_CONVERTER_TEMPERATURE_THR2				(_IQ24(0.0F))		// 0 �C, PU = 100 �C

#define DEFAULT_KP_HEATER_MODULATION                	(_IQ24(5.0F))  	// 70 �C, PU = 100 �C
#define MAX_KP_HEATER_MODULATION                		(_IQ24(20.0F))  	// 120 �C, PU = 100 �C
#define MIN_KP_HEATER_MODULATION                		(_IQ24(0.0F))  	// 0 �C, PU = 100 �C

#define DEFAULT_KI_HEATER_MODULATION                	(_IQ24(1.0F))  // 75 �C, PU = 100 �C
#define MAX_KI_HEATER_MODULATION                		(_IQ24(5.0F))  	// 120 �C, PU = 100 �C
#define MIN_KI_HEATER_MODULATION                		(_IQ24(0.0F))  	// 0 �C, PU = 100 �C

#define DEFAULT_KD_HEATER_MODULATION                	(_IQ24(0.0F))  	// 80 �C, PU = 100 �C
#define MAX_KD_HEATER_MODULATION                		(_IQ24(1.2F))  	// 120 �C, PU = 100 �C
#define MIN_KD_HEATER_MODULATION                		(_IQ24(0.0F))  	// 0 �C, PU = 100 �C

#define DEFAULT_DEFROST_TIME_OFF					    (240)  	// 70 �C, PU = 100 �C
#define MAX_DEFROST_TIME_OFF						    (1000)  	// 120 �C, PU = 100 �C
#define MIN_DEFROST_TIME_OFF						    (0)  	// 0 �C, PU = 100 �C

#define DEFAULT_HEAT_OFF_DELTA_T    					(_IQ24(0.05F))  // 75 �C, PU = 100 �C
#define MAX_HEAT_OFF_DELTA_T						    (_IQ24(0.1F))  	// 120 �C, PU = 100 �C
#define MIN_HEAT_OFF_DELTA_T						    (_IQ24(0.0F))  	// 0 �C, PU = 100 �C

#define DEFAULT_DCDC_TEMPERATURE_THR2					(_IQ24(0.8F))  	// 80 �C, PU = 100 �C
#define MAX_DCDC_TEMPERATURE_THR2						(_IQ24(1.2F))  	// 120 �C, PU = 100 �C
#define MIN_DCDC_TEMPERATURE_THR2						(_IQ24(0.0F))  	// 0 �C, PU = 100 �C

#define DEFAULT_MINIMUM_SPEED_FOR_OIL_CHECK				(40)			// rps
#define MAX_MINIMUM_SPEED_FOR_OIL_CHECK					(100)			// rps
#define MIN_MINIMUM_SPEED_FOR_OIL_CHECK					(0)				// rps

#define DEFAULT_FORCED_SPEED_FOR_OIL_CHECK				(80)			// rps
#define MAX_FORCED_SPEED_FOR_OIL_CHECK					(100)			// rps
#define MIN_FORCED_SPEED_FOR_OIL_CHECK					(0)				// rps

#define DEFAULT_TIME_UNDER_SPEED_FOR_OIL_CHECK			(30)			// minutes
#define MAX_TIME_UNDER_SPEED_FOR_OIL_CHECK				(100)			// minutes
#define MIN_TIME_UNDER_SPEED_FOR_OIL_CHECK				(0)				// minutes

#define DEFAULT_TIME_FORCED_SPEED_FOR_OIL_CHECK			(3)				// minutes
#define MAX_TIME_FORCED_SPEED_FOR_OIL_CHECK				(100)			// minutes
#define MIN_TIME_FORCED_SPEED_FOR_OIL_CHECK				(0)				// minutes

#define DEFAULT_DEFROST_FORCE_TIME                      (180)           // 2 * minutes
#define MAX_DEFROST_FORCE_TIME                          (255)           // 2 * minutes
#define MIN_DEFROST_FORCE_TIME                          (0)             // 2 * minutes

#define DEFAULT_MINIMUM_NO_OF_START_1HR                   (10)           // no of starts
#define MAX_MINIMUM_NO_OF_START_1HR                       (20)           // no of starts
#define MIN_MINIMUM_NO_OF_START_1HR                        (0)           // no of starts

#define DEFAULT_PRESS_CONDINTION_START_COMP              _IQ24(0.1F)      // 10 bar, PU = 100 bar
#define MAX_PRESS_CONDINTION_START_COMP                  _IQ24(0.35F)      // 35 bar, PU = 100 bar
#define MIN_PRESS_CONDINTION_START_COMP                  _IQ24(0.0F)      // 0 bar, PU = 100 bar

#define DEFAULT_DISCHARGE_TEMPERATURE_THR0				(_IQ24(1.2F))	// 110 �C, PU = 100 �C
#define MAX_DISCHARGE_TEMPERATURE_THR0					(_IQ24(2.0F))	// 200 �C, PU = 100 �C
#define MIN_DISCHARGE_TEMPERATURE_THR0					(_IQ24(0.0F))	// 0 �C, PU = 100 �C

#define DEFAULT_DISCHARGE_TEMPERATURE_THR1				(_IQ24(1.1F))	// 120 �C, PU = 100 �C
#define MAX_DISCHARGE_TEMPERATURE_THR1					(_IQ24(2.0F))	// 200 �C, PU = 100 �C
#define MIN_DISCHARGE_TEMPERATURE_THR1					(_IQ24(0.0F))	// 0 �C, PU = 100 �C

#define DEFAULT_DISCHARGE_TEMPERATURE_THR2				(_IQ24(1.2F))	// 130 �C, PU = 100 �C
#define MAX_DISCHARGE_TEMPERATURE_THR2					(_IQ24(2.0F))	// 200 �C, PU = 100 �C
#define MIN_DISCHARGE_TEMPERATURE_THR2					(_IQ24(0.0F))	// 0 �C, PU = 100 �C

#define DEFAULT_EVAP_FANS_DELAY             			(1)
#define MAX_EVAP_FANS_DELAY             				(247)
#define MIN_EVAP_FANS_DELAY             				(1)

#define DEFAULT_TEV1_MODBUS_SLAVE_ADDR					(11)
#define MAX_TEV1_MODBUS_SLAVE_ADDR						(247)
#define MIN_TEV1_MODBUS_SLAVE_ADDR						(1)

#define DEFAULT_TEV_ECO_MODBUS_SLAVE_ADDR				(12)
#define MAX_TEV_ECO_MODBUS_SLAVE_ADDR						(247)
#define MIN_TEV_ECO_MODBUS_SLAVE_ADDR						(1)

#define DEFAULT_SUCT_PRESS_CTRL_STARTUP_PERCENT			(50)			// 50%
#define MAX_SUCT_PRESS_CTRL_STARTUP_PERCENT				(100)			// 100 %
#define MIN_SUCT_PRESS_CTRL_STARTUP_PERCENT				(0)				// 0 %

#define DEFAULT_SUCT_PRESS_CTRL_STARTUP_TIME			(60)			// seconds
#define MAX_SUCT_PRESS_CTRL_STARTUP_TIME				(255)			// seconds
#define MIN_SUCT_PRESS_CTRL_STARTUP_TIME				(0)				// seconds

#define DEFAULT_SUCT_PRESS_CTRL_THR0					(_IQ24(0.055F))	// 5.5 bar, PU = 100 bar
#define MAX_SUCT_PRESS_CTRL_THR0						(_IQ24(0.1F))	// 10 bar, PU = 100 bar
#define MIN_SUCT_PRESS_CTRL_THR0						(_IQ24(0.0F))	// 0 bar, PU = 100 bar

#define DEFAULT_SUCT_PRESS_CTRL_THR1					(_IQ24(0.057F))	// 5.7 bar, PU = 100 bar
#define MAX_SUCT_PRESS_CTRL_THR1						(_IQ24(0.1F))	// 10 bar, PU = 100 bar
#define MIN_SUCT_PRESS_CTRL_THR1						(_IQ24(0.0F))	// 0 bar, PU = 100 bar

#define DEFAULT_SUCT_PRESS_CTRL_OPEN_RATE				(1)				// 1% every second
#define MAX_SUCT_PRESS_CTRL_OPEN_RATE					(100)		 	// 100% every second
#define MIN_SUCT_PRESS_CTRL_OPEN_RATE					(0)		 		// 0% every second

#define DEFAULT_SUCT_PRESS_CTRL_CLOSE_RATE				(2)				// 2% every second
#define MAX_SUCT_PRESS_CTRL_CLOSE_RATE					(100)		 	// 100% every second
#define MIN_SUCT_PRESS_CTRL_CLOSE_RATE					(0)		 		// 0% every second

#define DEFAULT_ECO_VALVE_DELAY                         (180)           // seconds
#define MAX_ECO_VALVE_DELAY                             (255)           // seconds
#define MIN_ECO_VALVE_DELAY                             (0)             // seconds

#define DEFAULT_TEV1_DELAY                              (0)             // seconds
#define MAX_TEV1_DELAY                                  (255)           // seconds
#define MIN_TEV1_DELAY                                  (0)             // seconds

#define DEFAULT_COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_WARNING_TIME         (10)        // minutes
#define MAX_COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_WARNING_TIME             (255)       // minutes
#define MIN_COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_WARNING_TIME             (0)         // minutes

#define DEFAULT_COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_ALARM_TIME           (6)         // hours
#define MAX_COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_ALARM_TIME               (15)        // hours
#define MIN_COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_ALARM_TIME               (0)         // hours

#define DEFAULT_COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_MAX_TEMP             (_IQ24(0.1F))   // 10 �C, PU = 100 �C
#define MAX_COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_MAX_TEMP                 (_IQ24(1.0F))   // 100 �C, PU = 100 �C
#define MIN_COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_MAX_TEMP                 (_IQ24(0.0F))   // 0 �C, PU = 100 �C

#define DEFAULT_HALF_CONDENSER_SOLENOID_CONTROL_TEMP					(_IQ24(0.0F))	// 0 �C, PU = 100 �C
#define MAX_HALF_CONDENSER_SOLENOID_CONTROL_TEMP						(_IQ24(0.1F))	// 10 �C, PU = 100 �C
#define MIN_HALF_CONDENSER_SOLENOID_CONTROL_TEMP						(_IQ24(-0.25F))	// -25 �C, PU = 100 �C

#define DEFAULT_CONDENSER_CONTROL_SUCT_PRESS_LOW						(_IQ24(0.02F))	// 2 bar, PU = 100 bar
#define MAX_CONDENSER_CONTROL_SUCT_PRESS_LOW							(_IQ24(0.1F))	// 10 bar, PU = 100 bar
#define MIN_CONDENSER_CONTROL_SUCT_PRESS_LOW							(_IQ24(0.0F))	// 0 bar, PU = 100 bar

#define DEFAULT_CONDENSER_CONTROL_SUCT_PRESS_HIGH						(_IQ24(0.071F))	// 7.1 bar, PU = 100 bar
#define MAX_CONDENSER_CONTROL_SUCT_PRESS_HIGH							(_IQ24(0.1F))	// 10 bar, PU = 100 bar
#define MIN_CONDENSER_CONTROL_SUCT_PRESS_HIGH							(_IQ24(0.0F))	// 0 bar, PU = 100 bar

#define DEFAULT_CONDENSER_CONTROL_DISCHARGE_PRESS_LOW					(_IQ24(0.057F))	// 5.7 bar, PU = 100 bar
#define MAX_CONDENSER_CONTROL_DISCHARGE_PRESS_LOW						(_IQ24(0.3F))	// 30 bar, PU = 100 bar
#define MIN_CONDENSER_CONTROL_DISCHARGE_PRESS_LOW						(_IQ24(0.0F))	// 0 bar, PU = 100 bar

#define DEFAULT_CONDENSER_CONTROL_DISCHARGE_PRESS_HIGH					(_IQ24(0.12F))	// 12 bar, PU = 100 bar
#define MAX_CONDENSER_CONTROL_DISCHARGE_PRESS_HIGH						(_IQ24(0.3F))	// 30 bar, PU = 100 bar
#define MIN_CONDENSER_CONTROL_DISCHARGE_PRESS_HIGH						(_IQ24(0.0F))	// 0 bar, PU = 100 bar

#define DEFAULT_CONDENSER_CONTROL_DISCHARGE_PRESS_THR					(_IQ24(0.2F))	// 20 bar, PU = 100 bar
#define MAX_CONDENSER_CONTROL_DISCHARGE_PRESS_THR						(_IQ24(0.3F))	// 30 bar, PU = 100 bar
#define MIN_CONDENSER_CONTROL_DISCHARGE_PRESS_THR						(_IQ24(0.0F))	// 0 bar, PU = 100 bar

/*******************************************/
#define DEFAULT_MIN_TCO        											(_IQ24(0.0F))     // 0 �C, PU = 100 �C
#define MAX_TCO_MIN            											(_IQ24(1.0F))     // 100 �C, PU = 100 �C
#define MIN_TCO_MIN            											(_IQ24(-1.0F))    // -100 �C, PU = 100 �C

#define DEFAULT_MAX_TCO        											(_IQ24(0.3F))  	  // 30 �C, PU = 100 �C
#define MAX_TCO_MAX            											(_IQ24(1.0F))     // 100 �C, PU = 100 �C
#define MIN_TCO_MAX            											(_IQ24(-1.0F))    // -100 �C, PU = 100 �C

#define DEFAULT_TENV_MIN         										(_IQ24(-0.3F)) 	  // -30 �C, PU = 100 �C
#define MAX_TENV_MIN             										(_IQ24(1.0F))     // 100 �C, PU = 100 �C
#define MIN_TENV_MIN             										(_IQ24(-1.0F))    // -100 �C, PU = 100 �C

#define DEFAULT_TENV_MAX         										(_IQ24(0.45F))    // 45 �C, PU = 100 �C
#define MAX_TENV_MAX             										(_IQ24(1.0F))     // 100 �C, PU = 100 �C
#define MIN_TENV_MAX             										(_IQ24(-1.0F))    // -100 �C, PU = 100 �C

#define DEFAULT_INC_COND_MIN     										(1)   			  // 1%
#define MAX_INC_COND_MIN         										(100)			  // 100%
#define MIN_INC_COND_MIN         										(0)   			  // 0%

#define DEFAULT_INC_COND_MAX     										(20)  			  // 20%
#define MAX_INC_COND_MAX         										(100) 			  // 100%
#define MIN_INC_COND_MAX         										(0)   			  // 0%

#define DEFAULT_TCOND_MIN        										(_IQ24(0.2F))  		// 20 �C, PU = 100 �C
#define MAX_TCOND_MIN           										(_IQ24(1.0F))  		// 100 �C, PU = 100 �C
#define MIN_TCOND_MIN           					 					(_IQ24(0.02F)) 		// 2 �C, PU = 100�C

#define DEFAULT_BEST_COP     											(_IQ24(0.1F))  		// 10 �C, PU = 100 �C
#define MAX_BEST_COP         											(_IQ24(0.5F))  		// 50 �C, PU = 100 �C
#define MIN_BEST_COP        		 									(_IQ24(-0.5F)) 		// -50 �C, PU = 100 �C

#define DEFAULT_TMOTMAX            										(_IQ24(0.75)) 		// 75 �C, PU = 100 �C
#define MAX_TMOTMAX                										(_IQ24(1.2))  		// 120 �C, PU = 100 �C
#define MIN_TMOTMAX                										(_IQ24(-0.5)) 		// -50 �C, PU = 100 �C

#define DEFAULT_TMOTMIN            										(_IQ24(0.65)) 		// 65 �C, PU = 100 �C
#define MAX_TMOTMIN                										(_IQ24(1.2))  		// 120 �C, PU = 100 �C
#define MIN_TMOTMIN                										(_IQ24(-0.5)) 		// -50 �C, PU = 100 �C

#define DEFAULT_CONDENSER_MANAGE_DELAY									(5)   				// seconds
#define MAX_CONDENSER_MANAGE_DELAY										(250) 				// seconds
#define MIN_CONDENSER_MANAGE_DELAY										(0)   				// seconds

#define DEFAULT_DEFROST_COIL_FIN_TEMP                                  (_IQ24(0.08F))       // 8 �C, PU = 100 �C
#define MAX_DEFROST_COIL_FIN_TEMP                                      (_IQ24(0.3F))        // 30 �C, PU = 100 �C
#define MIN_DEFROST_COIL_FIN_TEMP                                      (_IQ24(-0.3F))       // -30 �C, PU = 100 �C

#define DEFAULT_DEFROST_MAX_TIME                                        (20)        // minutes
#define MAX_DEFROST_MAX_TIME                                            (255)       // minutes
#define MIN_DEFROST_MAX_TIME                                            (0)         // minutes

#define DEFAULT_DEFROST_MIN_TIME                                        (120)       // minutes
#define MAX_DEFROST_MIN_TIME                                            (255)       // minutes
#define MIN_DEFROST_MIN_TIME                                            (0)         // minutes

#define DEFAULT_HEATER_2_COUNTER_REF                                    (1)       // minutes
#define MAX_HEATER_2_COUNTER_REF                                        (255)       // minutes
#define MIN_HEATER_2_COUNTER_REF                                        (0)         // minutes

#define DEFAULT_HEATER_3_COUNTER_REF                                    (1)       // minutes
#define MAX_HEATER_3_COUNTER_REF                                        (255)       // minutes
#define MIN_HEATER_3_COUNTER_REF                                        (0)         // minutes

#define DEFAULT_DELTA_HEATER_TEMP                                        (_IQ(0.04))       // minutes
#define MAX_DELTA_HEATER_TEMP                                            (_IQ(0.2))       // minutes
#define MIN_DELTA_HEATER_TEMP                                            (_IQ(0.0))         // minutes



void parameters_init(void);

extern _iq24 example_1;
extern Uint16 example_2;
extern _iq24 high_discharge_pressure_limit;
extern _iq24 high_discharge_pressure_limit_delta1;
extern _iq24 high_discharge_pressure_limit_delta2;

extern _iq24 low_suction_pressure_limit;
extern _iq24 low_suction_pressure_delta1;
extern _iq24 low_suction_pressure_delta2;
extern _iq24 min_pressure_difference_1;
extern _iq24 min_pressure_difference_2;

extern Uint16 compressor_max_speed;
extern Uint16 compressor_50_rps_speed ;
extern Uint16 compressor_speed_stepup ;
extern Uint16 compressor_speed_stepdown ;
extern _iq24 operation_mode_selector;
extern _iq24 cool_mod_delta_t ;
extern _iq24 mod_off_delta_t ;
extern _iq24 off_heating_delta_t ;
extern _iq24 off_mod_delta_t_1 ;
extern _iq24 off_mod_delta_t_2;
extern _iq24 mod_cool_delta_t ;
extern Uint16 mod_off_time ;
extern Uint16 off_heat_time;
extern Uint16 fan_cond_max_speed_down ;
extern Uint16 fan_cond_max_speed_up ;
extern Uint16 off_mod_time ;
extern Uint16 power_comp_max;
extern Uint16 compressor_max_acceleration;
extern Uint16 compressor_max_deceleration;
extern _iq24 kp_thermo_modulation;
extern _iq24 ki_thermo_modulation;
extern _iq24 kd_thermo_modulation;
extern _iq24 kp_heater_modulation;
extern _iq24 ki_heater_modulation;
extern _iq24 kd_heater_modulation;
extern _iq24 converter_temperature_thr0;
extern _iq24 converter_temperature_thr1;
extern _iq24 converter_temperature_thr2;
extern Uint16 defrost_time_off;
extern _iq24 heating_off_delta_t;
extern _iq24 dcdc_temperature_thr2;
extern Uint16 minimum_speed_for_oil_check;
extern Uint16 forced_speed_for_oil_check;
extern Uint16 time_under_speed_for_oil_check;
extern Uint16 time_forced_speed_for_oil_check;
extern _iq24 discharge_temperature_thr0;
extern _iq24 discharge_temperature_thr1;
extern _iq24 discharge_temperature_thr2;
extern Uint16 evap_fans_delay;
extern Uint16 tev1_modbus_slave_address;
extern Uint16 tev_eco_modbus_slave_address;
extern Uint16 suct_press_ctrl_startup_percent;
extern Uint16 suct_press_ctrl_startup_time;
extern _iq24 suct_press_ctrl_thr0;
extern _iq24 suct_press_ctrl_thr1;
extern Uint16 suct_press_ctrl_open_rate;
extern Uint16 suct_press_ctrl_close_rate;
extern Uint16 eco_valve_delay;
extern Uint16 tev1_delay;
extern Uint16 compressor_low_discharge_superheat_warning_time;
extern Uint16 compressor_low_discharge_superheat_alarm_time;
extern _iq24 compressor_low_discharge_superheat_max_temp;
extern _iq24 half_condenser_control_temp;
extern _iq24 half_condenser_control_suct_press_low;
extern _iq24 half_condenser_control_suct_press_high;
extern _iq24 half_condenser_control_discharge_press_low;
extern _iq24 half_condenser_control_discharge_press_high;
extern _iq24 half_condenser_control_discharge_press_thr;
extern _iq24 min_tco;
extern _iq24 max_tco;
extern Uint16 inc_cond_min;
extern Uint16 inc_cond_max;
extern _iq24 t_env_min;
extern _iq24 t_env_max;
extern _iq24 t_cond_min;
extern _iq24 best_cop;
extern _iq24 t_mot_max;
extern _iq24 t_mot_min;
extern Uint16 condenser_manage_delay;
extern _iq24 defrost_coil_fin_temp;
extern Uint16 defrost_max_time;
extern Uint16 defrost_min_time;
extern Uint16 defrost_force_time;
extern Uint16 minimum_no_of_start_1hr;
extern _iq24  press_condintion_start_comp;
extern Uint16 heater_2_counter_ref;
extern Uint16 heater_3_counter_ref;
extern _iq24 delta_heater_temp;

#endif /*PARAMETERS_H_*/
