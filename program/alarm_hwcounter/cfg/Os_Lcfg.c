/* Os_Lcfg.c */
#include "kernel/kernel_int.h"
#include "Os_Lcfg.h"

#ifndef TOPPERS_EMPTY_LABEL
#define TOPPERS_EMPTY_LABEL(x, y) x y[0]
#endif

/*
 *  Default Definitions of Trace Log Macros
 */

#ifndef LOG_ISR_ENTER
#define LOG_ISR_ENTER(isrid)
#endif /* LOG_ISR_ENTER */

#ifndef LOG_ISR_LEAVE
#define LOG_ISR_LEAVE(isrid)
#endif /* LOG_ISR_LEAVE */

/*
 *  Include Directives (#include)
 */

#include "toppers_atk2.h"
#include "target_hw_counter.h"
#include "target_serial.h"

const AlarmType					kernel_tnum_alarm				= TNUM_ALARM;
const CounterType				kernel_tnum_counter			= TNUM_COUNTER;
const CounterType				kernel_tnum_hardcounter		= TNUM_HARDCOUNTER;
const ISRType					kernel_tnum_isr2				= TNUM_ISR2;
const ResourceType				kernel_tnum_stdresource		= TNUM_STD_RESOURCE;
const TaskType					kernel_tnum_task				= TNUM_TASK;
const TaskType					kernel_tnum_exttask			= TNUM_EXTTASK;
const AppModeType				kernel_tnum_appmode			= TNUM_APP_MODE;
const ScheduleTableType			kernel_tnum_scheduletable		= TNUM_SCHEDULETABLE;
const ScheduleTableType			kernel_tnum_implscheduletable	= TNUM_IMPLSCHEDULETABLE;


/****** Object TASK ******/

static StackType kernel_stack_event_task[COUNT_STK_T(592U)];
static StackType kernel_shared_stack_5[COUNT_STK_T(592U)];
static StackType kernel_shared_stack_10[COUNT_STK_T(592U)];

const TINIB kernel_tinib_table[TNUM_TASK] = {
	{
		&TASKNAME(event_task),
		ROUND_STK_T(592U),
		kernel_stack_event_task,
		5,
		5,
		(1U) - 1U,
		0x00000001U
	},
	{
		&TASKNAME(main_task),
		ROUND_STK_T(592U),
		kernel_shared_stack_5,
		10,
		10,
		(1U) - 1U,
		0x00000001U
	},
	{
		&TASKNAME(hpri_task),
		ROUND_STK_T(592U),
		kernel_shared_stack_10,
		5,
		5,
		(1U) - 1U,
		0x00000000U
	}
};

TCB kernel_tcb_table[TNUM_TASK];


/****** Object COUNTER ******/

const CNTINIB kernel_cntinib_table[TNUM_COUNTER] = {
	{ 536870911U, (536870911U * 2U) + 1U, 10U, 1000U }
};

CNTCB kernel_cntcb_table[TNUM_COUNTER];
const HWCNTINIB kernel_hwcntinib_table[TNUM_HARDCOUNTER] = 
{
	{
		&init_hwcounter_MAIN_HW_COUNTER,
		&start_hwcounter_MAIN_HW_COUNTER,
		&stop_hwcounter_MAIN_HW_COUNTER,
		&set_hwcounter_MAIN_HW_COUNTER,
		&get_hwcounter_MAIN_HW_COUNTER,
		&cancel_hwcounter_MAIN_HW_COUNTER,
		&trigger_hwcounter_MAIN_HW_COUNTER,
		&int_clear_hwcounter_MAIN_HW_COUNTER,
		&int_cancel_hwcounter_MAIN_HW_COUNTER,
		&increment_hwcounter_MAIN_HW_COUNTER,
		125U			/* 0.000000125 * 1000000000 */ 
	}
};


/****** Object ALARM ******/

static void
activate_alarm_1(void);
static void
activate_alarm_1(void)
{
	(void) kernel_activate_task_action(hpri_task);
}

static void
setevent_alarm_2(void);
static void
setevent_alarm_2(void)
{
	(void) kernel_set_event_action(event_task, EVENT_WUP);
}


const ALMINIB kernel_alminib_table[TNUM_ALARM] = {
	{ &(kernel_cntcb_table[MAIN_HW_COUNTER]), &activate_alarm_1, 0x00000000U, 0U, 0U, ACTIVATETASK & CALLBACK },
	{ &(kernel_cntcb_table[MAIN_HW_COUNTER]), &setevent_alarm_2, 0x00000000U, 0U, 0U, SETEVENT & CALLBACK },
	{ &(kernel_cntcb_table[MAIN_HW_COUNTER]), ALARMCALLBACKNAME(func_alarm_callback), 0x00000000U, 0U, 0U, CALLBACK & CALLBACK }
};

ALMCB	kernel_almcb_table[TNUM_ALARM];

/****** Object SCHEDULETABLE ******/


TOPPERS_EMPTY_LABEL(const SCHTBLINIB, kernel_schtblinib_table);
TOPPERS_EMPTY_LABEL(SCHTBLCB, kernel_schtblcb_table);


/****** Object RESOURCE ******/

TOPPERS_EMPTY_LABEL(const RESINIB, kernel_resinib_table);
TOPPERS_EMPTY_LABEL(RESCB, kernel_rescb_table);


/****** Object ISR ******/


ISRCB kernel_isrcb_table[TNUM_ISR2];


void
kernel_object_initialize(void)
{
	kernel_interrupt_initialize();
	kernel_task_initialize();
	kernel_counter_initialize();
	kernel_alarm_initialize();
}


void
kernel_object_terminate(void)
{
	kernel_counter_terminate();
}


/*
 *  Interrupt Management Functions
 */

void
kernel_inthdr_72(void)
{
	i_begin_int(72U);
	LOG_ISR_ENTER(C2ISR_for_MAIN_HW_COUNTER);
	ISRNAME(C2ISR_for_MAIN_HW_COUNTER)();
	LOG_ISR_LEAVE(C2ISR_for_MAIN_HW_COUNTER);
	i_end_int(72U);
}
void
kernel_inthdr_114(void)
{
	i_begin_int(114U);
	LOG_ISR_ENTER(RxHwSerialInt);
	ISRNAME(RxHwSerialInt)();
	LOG_ISR_LEAVE(RxHwSerialInt);
	i_end_int(114U);
}

/* HardWare Counter Interrupt Handler(C2ISR) */
ISR(C2ISR_for_MAIN_HW_COUNTER)
{
	kernel_notify_hardware_counter(MAIN_HW_COUNTER);
}

/*
 *  Stack Area for Non-task Context
 */

#define TNUM_INTNO	UINT_C(2)
const InterruptNumberType kernel_tnum_intno = TNUM_INTNO;

const INTINIB kernel_intinib_table[TNUM_INTNO] = {
	{ (72U), ENABLE, (-1), 0x850U},
	{ (114U), ENABLE, (-2), 0x450U}
};

static StackType			kernel_ostack[COUNT_STK_T(0x950U)];
#define TOPPERS_OSTKSZ		ROUND_STK_T(0x950U)
#define TOPPERS_OSTK		kernel_ostack

const MemorySizeType	kernel_ostksz = TOPPERS_OSTKSZ;
StackType * const		kernel_ostk = (StackType *) TOPPERS_OSTK;

#ifdef TOPPERS_OSTKPT
StackType * const	kernel_ostkpt = TOPPERS_OSTKPT(TOPPERS_OSTK, TOPPERS_OSTKSZ);
#endif /* TOPPERS_OSTKPT */


#ifdef TOPPERS_ENABLE_TRACE
const char8 *
kernel_appid_str(AppModeType id)
{
	const char8	*appid_str;
	switch (id) {
	case AppMode1:
		appid_str = "AppMode1";
		break;
	default:
		appid_str = "";
		break;
	}
	return(appid_str);
}
const char8 *
kernel_tskid_str(TaskType id)
{
	const char8	*tskid_str;
	switch (id) {
	case event_task:
		tskid_str = "event_task";
		break;
	case main_task:
		tskid_str = "main_task";
		break;
	case hpri_task:
		tskid_str = "hpri_task";
		break;
	case INVALID_TASK:
		tskid_str = "INVALID_TASK";
		break;
	default:
		tskid_str = "";
		break;
	}
	return(tskid_str);
}

const char8 *
kernel_isrid_str(ISRType id)
{
	const char8	*isrid_str;
	switch (id) {
	case C2ISR_for_MAIN_HW_COUNTER:
		isrid_str = "C2ISR_for_MAIN_HW_COUNTER";
		break;
	case RxHwSerialInt:
		isrid_str = "RxHwSerialInt";
		break;
	case INVALID_ISR:
		isrid_str = "INVALID_ISR";
		break;
	default:
		isrid_str = "";
		break;
	}
	return(isrid_str);
}

const char8 *
kernel_cntid_str(CounterType id)
{
	const char8	*cntid_str;
	switch (id) {
	case MAIN_HW_COUNTER:
		cntid_str = "MAIN_HW_COUNTER";
		break;
	default:
		cntid_str = "";
		break;
	}
	return(cntid_str);
}

const char8 *
kernel_almid_str(AlarmType id)
{
	const char8	*almid_str;
	switch (id) {
	case alarm_act_task:
		almid_str = "alarm_act_task";
		break;
	case alarm_event:
		almid_str = "alarm_event";
		break;
	case alarm_callback:
		almid_str = "alarm_callback";
		break;
	default:
		almid_str = "";
		break;
	}
	return(almid_str);
}

const char8 *
kernel_resid_str(ResourceType id)
{
	return("");
}

const char8 *
kernel_schtblid_str(ScheduleTableType id)
{
	return("");
}

const char8 *
kernel_evtid_str(TaskType task, EventMaskType event)
{
	const char8	*evtid_str;
	switch (task) {
	case event_task:
		switch (event) {
		case EVENT_WUP:
			evtid_str = "EVENT_WUP";
			break;
		default:
			evtid_str = NULL;
			break;
		}
		break;
	case main_task:
		evtid_str = NULL;
		break;
	case hpri_task:
		evtid_str = NULL;
		break;
	default:
		evtid_str = NULL;
		break;
	}
	if (evtid_str == NULL) {
		if (event == EVENT_WUP) {
			evtid_str = "EVENT_WUP";
		}
	}
	return(evtid_str);
}
#endif /* TOPPERS_ENABLE_TRACE */

const uint16 kernel_pmr_isr2_mask = 0xffc0;
const uint16 kernel_pmr_isr1_mask = 0x3f;
const FunctionRefType kernel_isr_tbl[TNUM_INT] = {
	kernel_default_int_handler,	/* 0 */
	kernel_default_int_handler,	/* 1 */
	kernel_default_int_handler,	/* 2 */
	kernel_default_int_handler,	/* 3 */
	kernel_default_int_handler,	/* 4 */
	kernel_default_int_handler,	/* 5 */
	kernel_default_int_handler,	/* 6 */
	kernel_default_int_handler,	/* 7 */
	kernel_default_int_handler,	/* 8 */
	kernel_default_int_handler,	/* 9 */
	kernel_default_int_handler,	/* 10 */
	kernel_default_int_handler,	/* 11 */
	kernel_default_int_handler,	/* 12 */
	kernel_default_int_handler,	/* 13 */
	kernel_default_int_handler,	/* 14 */
	kernel_default_int_handler,	/* 15 */
	kernel_default_int_handler,	/* 16 */
	kernel_default_int_handler,	/* 17 */
	kernel_default_int_handler,	/* 18 */
	kernel_default_int_handler,	/* 19 */
	kernel_default_int_handler,	/* 20 */
	kernel_default_int_handler,	/* 21 */
	kernel_default_int_handler,	/* 22 */
	kernel_default_int_handler,	/* 23 */
	kernel_default_int_handler,	/* 24 */
	kernel_default_int_handler,	/* 25 */
	kernel_default_int_handler,	/* 26 */
	kernel_default_int_handler,	/* 27 */
	kernel_default_int_handler,	/* 28 */
	kernel_default_int_handler,	/* 29 */
	kernel_default_int_handler,	/* 30 */
	kernel_default_int_handler,	/* 31 */
	kernel_default_int_handler,	/* 32 */
	kernel_default_int_handler,	/* 33 */
	kernel_default_int_handler,	/* 34 */
	kernel_default_int_handler,	/* 35 */
	kernel_default_int_handler,	/* 36 */
	kernel_default_int_handler,	/* 37 */
	kernel_default_int_handler,	/* 38 */
	kernel_default_int_handler,	/* 39 */
	kernel_default_int_handler,	/* 40 */
	kernel_default_int_handler,	/* 41 */
	kernel_default_int_handler,	/* 42 */
	kernel_default_int_handler,	/* 43 */
	kernel_default_int_handler,	/* 44 */
	kernel_default_int_handler,	/* 45 */
	kernel_default_int_handler,	/* 46 */
	kernel_default_int_handler,	/* 47 */
	kernel_default_int_handler,	/* 48 */
	kernel_default_int_handler,	/* 49 */
	kernel_default_int_handler,	/* 50 */
	kernel_default_int_handler,	/* 51 */
	kernel_default_int_handler,	/* 52 */
	kernel_default_int_handler,	/* 53 */
	kernel_default_int_handler,	/* 54 */
	kernel_default_int_handler,	/* 55 */
	kernel_default_int_handler,	/* 56 */
	kernel_default_int_handler,	/* 57 */
	kernel_default_int_handler,	/* 58 */
	kernel_default_int_handler,	/* 59 */
	kernel_default_int_handler,	/* 60 */
	kernel_default_int_handler,	/* 61 */
	kernel_default_int_handler,	/* 62 */
	kernel_default_int_handler,	/* 63 */
	kernel_default_int_handler,	/* 64 */
	kernel_default_int_handler,	/* 65 */
	kernel_default_int_handler,	/* 66 */
	kernel_default_int_handler,	/* 67 */
	kernel_default_int_handler,	/* 68 */
	kernel_default_int_handler,	/* 69 */
	kernel_default_int_handler,	/* 70 */
	kernel_default_int_handler,	/* 71 */
	kernel_inthdr_72,	/* 72 */
	kernel_default_int_handler,	/* 73 */
	kernel_default_int_handler,	/* 74 */
	kernel_default_int_handler,	/* 75 */
	kernel_default_int_handler,	/* 76 */
	kernel_default_int_handler,	/* 77 */
	kernel_default_int_handler,	/* 78 */
	kernel_default_int_handler,	/* 79 */
	kernel_default_int_handler,	/* 80 */
	kernel_default_int_handler,	/* 81 */
	kernel_default_int_handler,	/* 82 */
	kernel_default_int_handler,	/* 83 */
	kernel_default_int_handler,	/* 84 */
	kernel_default_int_handler,	/* 85 */
	kernel_default_int_handler,	/* 86 */
	kernel_default_int_handler,	/* 87 */
	kernel_default_int_handler,	/* 88 */
	kernel_default_int_handler,	/* 89 */
	kernel_default_int_handler,	/* 90 */
	kernel_default_int_handler,	/* 91 */
	kernel_default_int_handler,	/* 92 */
	kernel_default_int_handler,	/* 93 */
	kernel_default_int_handler,	/* 94 */
	kernel_default_int_handler,	/* 95 */
	kernel_default_int_handler,	/* 96 */
	kernel_default_int_handler,	/* 97 */
	kernel_default_int_handler,	/* 98 */
	kernel_default_int_handler,	/* 99 */
	kernel_default_int_handler,	/* 100 */
	kernel_default_int_handler,	/* 101 */
	kernel_default_int_handler,	/* 102 */
	kernel_default_int_handler,	/* 103 */
	kernel_default_int_handler,	/* 104 */
	kernel_default_int_handler,	/* 105 */
	kernel_default_int_handler,	/* 106 */
	kernel_default_int_handler,	/* 107 */
	kernel_default_int_handler,	/* 108 */
	kernel_default_int_handler,	/* 109 */
	kernel_default_int_handler,	/* 110 */
	kernel_default_int_handler,	/* 111 */
	kernel_default_int_handler,	/* 112 */
	kernel_default_int_handler,	/* 113 */
	kernel_inthdr_114,	/* 114 */
	kernel_default_int_handler,	/* 115 */
	kernel_default_int_handler,	/* 116 */
	kernel_default_int_handler,	/* 117 */
	kernel_default_int_handler,	/* 118 */
	kernel_default_int_handler,	/* 119 */
	kernel_default_int_handler,	/* 120 */
	kernel_default_int_handler,	/* 121 */
	kernel_default_int_handler,	/* 122 */
	kernel_default_int_handler,	/* 123 */
	kernel_default_int_handler,	/* 124 */
	kernel_default_int_handler,	/* 125 */
	kernel_default_int_handler,	/* 126 */
	kernel_default_int_handler,	/* 127 */
	kernel_default_int_handler,	/* 128 */
	kernel_default_int_handler,	/* 129 */
	kernel_default_int_handler,	/* 130 */
	kernel_default_int_handler,	/* 131 */
	kernel_default_int_handler,	/* 132 */
	kernel_default_int_handler,	/* 133 */
	kernel_default_int_handler,	/* 134 */
	kernel_default_int_handler,	/* 135 */
	kernel_default_int_handler,	/* 136 */
	kernel_default_int_handler,	/* 137 */
	kernel_default_int_handler,	/* 138 */
	kernel_default_int_handler,	/* 139 */
	kernel_default_int_handler,	/* 140 */
	kernel_default_int_handler,	/* 141 */
	kernel_default_int_handler,	/* 142 */
	kernel_default_int_handler,	/* 143 */
	kernel_default_int_handler,	/* 144 */
	kernel_default_int_handler,	/* 145 */
	kernel_default_int_handler,	/* 146 */
	kernel_default_int_handler,	/* 147 */
	kernel_default_int_handler,	/* 148 */
	kernel_default_int_handler,	/* 149 */
	kernel_default_int_handler,	/* 150 */
	kernel_default_int_handler,	/* 151 */
	kernel_default_int_handler,	/* 152 */
	kernel_default_int_handler,	/* 153 */
	kernel_default_int_handler,	/* 154 */
	kernel_default_int_handler,	/* 155 */
	kernel_default_int_handler,	/* 156 */
	kernel_default_int_handler,	/* 157 */
	kernel_default_int_handler,	/* 158 */
	kernel_default_int_handler,	/* 159 */
	kernel_default_int_handler,	/* 160 */
	kernel_default_int_handler,	/* 161 */
	kernel_default_int_handler,	/* 162 */
	kernel_default_int_handler,	/* 163 */
	kernel_default_int_handler,	/* 164 */
	kernel_default_int_handler,	/* 165 */
	kernel_default_int_handler,	/* 166 */
	kernel_default_int_handler,	/* 167 */
	kernel_default_int_handler,	/* 168 */
	kernel_default_int_handler,	/* 169 */
	kernel_default_int_handler,	/* 170 */
	kernel_default_int_handler,	/* 171 */
	kernel_default_int_handler,	/* 172 */
	kernel_default_int_handler,	/* 173 */
	kernel_default_int_handler,	/* 174 */
	kernel_default_int_handler,	/* 175 */
	kernel_default_int_handler,	/* 176 */
	kernel_default_int_handler,	/* 177 */
	kernel_default_int_handler,	/* 178 */
	kernel_default_int_handler,	/* 179 */
	kernel_default_int_handler,	/* 180 */
	kernel_default_int_handler,	/* 181 */
	kernel_default_int_handler,	/* 182 */
	kernel_default_int_handler,	/* 183 */
	kernel_default_int_handler,	/* 184 */
	kernel_default_int_handler,	/* 185 */
	kernel_default_int_handler,	/* 186 */
	kernel_default_int_handler,	/* 187 */
	kernel_default_int_handler,	/* 188 */
	kernel_default_int_handler,	/* 189 */
	kernel_default_int_handler,	/* 190 */
	kernel_default_int_handler,	/* 191 */
	kernel_default_int_handler,	/* 192 */
	kernel_default_int_handler,	/* 193 */
	kernel_default_int_handler,	/* 194 */
	kernel_default_int_handler,	/* 195 */
	kernel_default_int_handler,	/* 196 */
	kernel_default_int_handler,	/* 197 */
	kernel_default_int_handler,	/* 198 */
	kernel_default_int_handler,	/* 199 */
	kernel_default_int_handler,	/* 200 */
	kernel_default_int_handler,	/* 201 */
	kernel_default_int_handler,	/* 202 */
	kernel_default_int_handler,	/* 203 */
	kernel_default_int_handler,	/* 204 */
	kernel_default_int_handler,	/* 205 */
	kernel_default_int_handler,	/* 206 */
	kernel_default_int_handler,	/* 207 */
	kernel_default_int_handler,	/* 208 */
	kernel_default_int_handler,	/* 209 */
	kernel_default_int_handler,	/* 210 */
	kernel_default_int_handler,	/* 211 */
	kernel_default_int_handler,	/* 212 */
	kernel_default_int_handler,	/* 213 */
	kernel_default_int_handler,	/* 214 */
	kernel_default_int_handler,	/* 215 */
	kernel_default_int_handler,	/* 216 */
	kernel_default_int_handler,	/* 217 */
	kernel_default_int_handler,	/* 218 */
	kernel_default_int_handler,	/* 219 */
	kernel_default_int_handler,	/* 220 */
	kernel_default_int_handler,	/* 221 */
	kernel_default_int_handler,	/* 222 */
	kernel_default_int_handler,	/* 223 */
	kernel_default_int_handler,	/* 224 */
	kernel_default_int_handler,	/* 225 */
	kernel_default_int_handler,	/* 226 */
	kernel_default_int_handler,	/* 227 */
	kernel_default_int_handler,	/* 228 */
	kernel_default_int_handler,	/* 229 */
	kernel_default_int_handler,	/* 230 */
	kernel_default_int_handler,	/* 231 */
	kernel_default_int_handler,	/* 232 */
	kernel_default_int_handler,	/* 233 */
	kernel_default_int_handler,	/* 234 */
	kernel_default_int_handler,	/* 235 */
	kernel_default_int_handler,	/* 236 */
	kernel_default_int_handler,	/* 237 */
	kernel_default_int_handler,	/* 238 */
	kernel_default_int_handler,	/* 239 */
	kernel_default_int_handler,	/* 240 */
	kernel_default_int_handler,	/* 241 */
	kernel_default_int_handler,	/* 242 */
	kernel_default_int_handler,	/* 243 */
	kernel_default_int_handler,	/* 244 */
	kernel_default_int_handler,	/* 245 */
	kernel_default_int_handler,	/* 246 */
	kernel_default_int_handler,	/* 247 */
	kernel_default_int_handler,	/* 248 */
	kernel_default_int_handler,	/* 249 */
	kernel_default_int_handler,	/* 250 */
	kernel_default_int_handler,	/* 251 */
	kernel_default_int_handler,	/* 252 */
	kernel_default_int_handler,	/* 253 */
	kernel_default_int_handler,	/* 254 */
	kernel_default_int_handler,	/* 255 */
	kernel_default_int_handler,	/* 256 */
	kernel_default_int_handler,	/* 257 */
	kernel_default_int_handler,	/* 258 */
	kernel_default_int_handler,	/* 259 */
	kernel_default_int_handler,	/* 260 */
	kernel_default_int_handler,	/* 261 */
	kernel_default_int_handler,	/* 262 */
	kernel_default_int_handler,	/* 263 */
	kernel_default_int_handler,	/* 264 */
	kernel_default_int_handler,	/* 265 */
	kernel_default_int_handler,	/* 266 */
	kernel_default_int_handler,	/* 267 */
	kernel_default_int_handler,	/* 268 */
	kernel_default_int_handler,	/* 269 */
	kernel_default_int_handler,	/* 270 */
	kernel_default_int_handler,	/* 271 */
	kernel_default_int_handler,	/* 272 */
	kernel_default_int_handler,	/* 273 */
	kernel_default_int_handler,	/* 274 */
	kernel_default_int_handler,	/* 275 */
	kernel_default_int_handler,	/* 276 */
	kernel_default_int_handler,	/* 277 */
	kernel_default_int_handler,	/* 278 */
	kernel_default_int_handler,	/* 279 */
	kernel_default_int_handler,	/* 280 */
	kernel_default_int_handler,	/* 281 */
	kernel_default_int_handler,	/* 282 */
	kernel_default_int_handler,	/* 283 */
	kernel_default_int_handler,	/* 284 */
	kernel_default_int_handler,	/* 285 */
	kernel_default_int_handler,	/* 286 */
	kernel_default_int_handler	/* 287 */
};

ISRCB *const kernel_isr_p_isrcb_tbl[TNUM_INT] = {
	NULL,	/* 0 */
	NULL,	/* 1 */
	NULL,	/* 2 */
	NULL,	/* 3 */
	NULL,	/* 4 */
	NULL,	/* 5 */
	NULL,	/* 6 */
	NULL,	/* 7 */
	NULL,	/* 8 */
	NULL,	/* 9 */
	NULL,	/* 10 */
	NULL,	/* 11 */
	NULL,	/* 12 */
	NULL,	/* 13 */
	NULL,	/* 14 */
	NULL,	/* 15 */
	NULL,	/* 16 */
	NULL,	/* 17 */
	NULL,	/* 18 */
	NULL,	/* 19 */
	NULL,	/* 20 */
	NULL,	/* 21 */
	NULL,	/* 22 */
	NULL,	/* 23 */
	NULL,	/* 24 */
	NULL,	/* 25 */
	NULL,	/* 26 */
	NULL,	/* 27 */
	NULL,	/* 28 */
	NULL,	/* 29 */
	NULL,	/* 30 */
	NULL,	/* 31 */
	NULL,	/* 32 */
	NULL,	/* 33 */
	NULL,	/* 34 */
	NULL,	/* 35 */
	NULL,	/* 36 */
	NULL,	/* 37 */
	NULL,	/* 38 */
	NULL,	/* 39 */
	NULL,	/* 40 */
	NULL,	/* 41 */
	NULL,	/* 42 */
	NULL,	/* 43 */
	NULL,	/* 44 */
	NULL,	/* 45 */
	NULL,	/* 46 */
	NULL,	/* 47 */
	NULL,	/* 48 */
	NULL,	/* 49 */
	NULL,	/* 50 */
	NULL,	/* 51 */
	NULL,	/* 52 */
	NULL,	/* 53 */
	NULL,	/* 54 */
	NULL,	/* 55 */
	NULL,	/* 56 */
	NULL,	/* 57 */
	NULL,	/* 58 */
	NULL,	/* 59 */
	NULL,	/* 60 */
	NULL,	/* 61 */
	NULL,	/* 62 */
	NULL,	/* 63 */
	NULL,	/* 64 */
	NULL,	/* 65 */
	NULL,	/* 66 */
	NULL,	/* 67 */
	NULL,	/* 68 */
	NULL,	/* 69 */
	NULL,	/* 70 */
	NULL,	/* 71 */
	&(kernel_isrcb_table[0]),	/* 72 */
	NULL,	/* 73 */
	NULL,	/* 74 */
	NULL,	/* 75 */
	NULL,	/* 76 */
	NULL,	/* 77 */
	NULL,	/* 78 */
	NULL,	/* 79 */
	NULL,	/* 80 */
	NULL,	/* 81 */
	NULL,	/* 82 */
	NULL,	/* 83 */
	NULL,	/* 84 */
	NULL,	/* 85 */
	NULL,	/* 86 */
	NULL,	/* 87 */
	NULL,	/* 88 */
	NULL,	/* 89 */
	NULL,	/* 90 */
	NULL,	/* 91 */
	NULL,	/* 92 */
	NULL,	/* 93 */
	NULL,	/* 94 */
	NULL,	/* 95 */
	NULL,	/* 96 */
	NULL,	/* 97 */
	NULL,	/* 98 */
	NULL,	/* 99 */
	NULL,	/* 100 */
	NULL,	/* 101 */
	NULL,	/* 102 */
	NULL,	/* 103 */
	NULL,	/* 104 */
	NULL,	/* 105 */
	NULL,	/* 106 */
	NULL,	/* 107 */
	NULL,	/* 108 */
	NULL,	/* 109 */
	NULL,	/* 110 */
	NULL,	/* 111 */
	NULL,	/* 112 */
	NULL,	/* 113 */
	&(kernel_isrcb_table[1]),	/* 114 */
	NULL,	/* 115 */
	NULL,	/* 116 */
	NULL,	/* 117 */
	NULL,	/* 118 */
	NULL,	/* 119 */
	NULL,	/* 120 */
	NULL,	/* 121 */
	NULL,	/* 122 */
	NULL,	/* 123 */
	NULL,	/* 124 */
	NULL,	/* 125 */
	NULL,	/* 126 */
	NULL,	/* 127 */
	NULL,	/* 128 */
	NULL,	/* 129 */
	NULL,	/* 130 */
	NULL,	/* 131 */
	NULL,	/* 132 */
	NULL,	/* 133 */
	NULL,	/* 134 */
	NULL,	/* 135 */
	NULL,	/* 136 */
	NULL,	/* 137 */
	NULL,	/* 138 */
	NULL,	/* 139 */
	NULL,	/* 140 */
	NULL,	/* 141 */
	NULL,	/* 142 */
	NULL,	/* 143 */
	NULL,	/* 144 */
	NULL,	/* 145 */
	NULL,	/* 146 */
	NULL,	/* 147 */
	NULL,	/* 148 */
	NULL,	/* 149 */
	NULL,	/* 150 */
	NULL,	/* 151 */
	NULL,	/* 152 */
	NULL,	/* 153 */
	NULL,	/* 154 */
	NULL,	/* 155 */
	NULL,	/* 156 */
	NULL,	/* 157 */
	NULL,	/* 158 */
	NULL,	/* 159 */
	NULL,	/* 160 */
	NULL,	/* 161 */
	NULL,	/* 162 */
	NULL,	/* 163 */
	NULL,	/* 164 */
	NULL,	/* 165 */
	NULL,	/* 166 */
	NULL,	/* 167 */
	NULL,	/* 168 */
	NULL,	/* 169 */
	NULL,	/* 170 */
	NULL,	/* 171 */
	NULL,	/* 172 */
	NULL,	/* 173 */
	NULL,	/* 174 */
	NULL,	/* 175 */
	NULL,	/* 176 */
	NULL,	/* 177 */
	NULL,	/* 178 */
	NULL,	/* 179 */
	NULL,	/* 180 */
	NULL,	/* 181 */
	NULL,	/* 182 */
	NULL,	/* 183 */
	NULL,	/* 184 */
	NULL,	/* 185 */
	NULL,	/* 186 */
	NULL,	/* 187 */
	NULL,	/* 188 */
	NULL,	/* 189 */
	NULL,	/* 190 */
	NULL,	/* 191 */
	NULL,	/* 192 */
	NULL,	/* 193 */
	NULL,	/* 194 */
	NULL,	/* 195 */
	NULL,	/* 196 */
	NULL,	/* 197 */
	NULL,	/* 198 */
	NULL,	/* 199 */
	NULL,	/* 200 */
	NULL,	/* 201 */
	NULL,	/* 202 */
	NULL,	/* 203 */
	NULL,	/* 204 */
	NULL,	/* 205 */
	NULL,	/* 206 */
	NULL,	/* 207 */
	NULL,	/* 208 */
	NULL,	/* 209 */
	NULL,	/* 210 */
	NULL,	/* 211 */
	NULL,	/* 212 */
	NULL,	/* 213 */
	NULL,	/* 214 */
	NULL,	/* 215 */
	NULL,	/* 216 */
	NULL,	/* 217 */
	NULL,	/* 218 */
	NULL,	/* 219 */
	NULL,	/* 220 */
	NULL,	/* 221 */
	NULL,	/* 222 */
	NULL,	/* 223 */
	NULL,	/* 224 */
	NULL,	/* 225 */
	NULL,	/* 226 */
	NULL,	/* 227 */
	NULL,	/* 228 */
	NULL,	/* 229 */
	NULL,	/* 230 */
	NULL,	/* 231 */
	NULL,	/* 232 */
	NULL,	/* 233 */
	NULL,	/* 234 */
	NULL,	/* 235 */
	NULL,	/* 236 */
	NULL,	/* 237 */
	NULL,	/* 238 */
	NULL,	/* 239 */
	NULL,	/* 240 */
	NULL,	/* 241 */
	NULL,	/* 242 */
	NULL,	/* 243 */
	NULL,	/* 244 */
	NULL,	/* 245 */
	NULL,	/* 246 */
	NULL,	/* 247 */
	NULL,	/* 248 */
	NULL,	/* 249 */
	NULL,	/* 250 */
	NULL,	/* 251 */
	NULL,	/* 252 */
	NULL,	/* 253 */
	NULL,	/* 254 */
	NULL,	/* 255 */
	NULL,	/* 256 */
	NULL,	/* 257 */
	NULL,	/* 258 */
	NULL,	/* 259 */
	NULL,	/* 260 */
	NULL,	/* 261 */
	NULL,	/* 262 */
	NULL,	/* 263 */
	NULL,	/* 264 */
	NULL,	/* 265 */
	NULL,	/* 266 */
	NULL,	/* 267 */
	NULL,	/* 268 */
	NULL,	/* 269 */
	NULL,	/* 270 */
	NULL,	/* 271 */
	NULL,	/* 272 */
	NULL,	/* 273 */
	NULL,	/* 274 */
	NULL,	/* 275 */
	NULL,	/* 276 */
	NULL,	/* 277 */
	NULL,	/* 278 */
	NULL,	/* 279 */
	NULL,	/* 280 */
	NULL,	/* 281 */
	NULL,	/* 282 */
	NULL,	/* 283 */
	NULL,	/* 284 */
	NULL,	/* 285 */
	NULL,	/* 286 */
	NULL	/* 287 */
};


