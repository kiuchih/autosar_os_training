/* Os_Lcfg.h */
#ifndef TOPPERS_OS_LCFG_H
#define TOPPERS_OS_LCFG_H

#define TNUM_ALARM				UINT_C(3)
#define TNUM_COUNTER			UINT_C(1)
#define TNUM_HARDCOUNTER		UINT_C(1)
#define TNUM_ISR2				UINT_C(2)
#define TNUM_STD_RESOURCE		UINT_C(0)
#define TNUM_TASK				UINT_C(3)
#define TNUM_EXTTASK			UINT_C(1)
#define TNUM_APP_MODE			UINT_C(1)
#define TNUM_SCHEDULETABLE		UINT_C(0)
#define TNUM_IMPLSCHEDULETABLE	UINT_C(0)

/*
 *  Default Definitions of Trace Log Macros
 */

#ifndef TOPPERS_ENABLE_TRACE
#ifndef LOG_USER_MARK
#define LOG_USER_MARK(str)
#endif /* LOG_USER_MARK */
#endif /* TOPPERS_ENABLE_TRACE */

/****** Object TASK ******/

#define event_task	UINT_C(0)
#define main_task	UINT_C(1)
#define hpri_task	UINT_C(2)

/****** Object COUNTER ******/

#define MAIN_HW_COUNTER	UINT_C(0)

#define OSMAXALLOWEDVALUE_MAIN_HW_COUNTER	((TickType) 536870911)
#define OSTICKSPERBASE_MAIN_HW_COUNTER	((TickType) 10)
#define OSMINCYCLE_MAIN_HW_COUNTER	((TickType) 1000)

#define OS_TICKS2SEC_MAIN_HW_COUNTER(tick)	(((PhysicalTimeType)125U) * (tick) / 1000000000U)	/* (0.000000125 * 1000000000) * (tick) / 1000000000 */
#define OS_TICKS2MS_MAIN_HW_COUNTER(tick)	(((PhysicalTimeType)125U) * (tick) / 1000000U)		/* (0.000000125 * 1000000000) * (tick) / 1000000 */
#define OS_TICKS2US_MAIN_HW_COUNTER(tick)	(((PhysicalTimeType)125U) * (tick) / 1000U)			/* (0.000000125 * 1000000000) * (tick) / 1000 */
#define OS_TICKS2NS_MAIN_HW_COUNTER(tick)	(((PhysicalTimeType)125U) * (tick))					/* (0.000000125 * 1000000000) * (tick) */

/****** Object ALARM ******/

#define alarm_act_task	UINT_C(0)
#define alarm_event	UINT_C(1)
#define alarm_callback	UINT_C(2)

/****** Object SCHEDULETABLE ******/


/****** Object RESOURCE ******/


/****** Object ISR ******/

#define C2ISR_for_MAIN_HW_COUNTER	UINT_C(0)
#define RxHwSerialInt	UINT_C(1)

/****** Object APPMODE ******/

#define AppMode1	UINT_C(0)

/****** Object EVENT ******/
#define EVENT_WUP	UINT_C(0x00000001)



#ifndef TOPPERS_MACRO_ONLY
#ifdef TOPPERS_ENABLE_TRACE
extern const char8 *kernel_appid_str(AppModeType id);
extern const char8 *kernel_tskid_str(TaskType id);
extern const char8 *kernel_isrid_str(ISRType id);
extern const char8 *kernel_cntid_str(CounterType id);
extern const char8 *kernel_almid_str(AlarmType id);
extern const char8 *kernel_resid_str(ResourceType id);
extern const char8 *kernel_schtblid_str(ScheduleTableType id);
extern const char8 *kernel_evtid_str(TaskType task, EventMaskType event);
#endif /* TOPPERS_ENABLE_TRACE */

/****** Object TASK ******/

extern TASK(event_task);
extern TASK(main_task);
extern TASK(hpri_task);

/****** Object ALARM ******/

extern ALARMCALLBACK(func_alarm_callback);

/*
 *  Interrupt Management Functions
 */

extern void kernel_inthdr_72(void);
extern void kernel_inthdr_114(void);
extern ISR(C2ISR_for_MAIN_HW_COUNTER);
extern ISR(RxHwSerialInt);

extern void init_hwcounter_MAIN_HW_COUNTER(TickType maxval, TimeType nspertick);
extern void start_hwcounter_MAIN_HW_COUNTER(void);
extern void stop_hwcounter_MAIN_HW_COUNTER(void);
extern void set_hwcounter_MAIN_HW_COUNTER(TickType exprtick);
extern TickType get_hwcounter_MAIN_HW_COUNTER(void);
extern void cancel_hwcounter_MAIN_HW_COUNTER(void);
extern void trigger_hwcounter_MAIN_HW_COUNTER(void);
extern void int_clear_hwcounter_MAIN_HW_COUNTER(void);
extern void int_cancel_hwcounter_MAIN_HW_COUNTER(void);
extern void increment_hwcounter_MAIN_HW_COUNTER(void);

#endif /* TOPPERS_MACRO_ONLY */
#endif /* TOPPERS_OS_LCFG_H */

