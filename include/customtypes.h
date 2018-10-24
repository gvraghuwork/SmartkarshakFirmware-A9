/*
 * customtypes.h
 *
 *  Created on: Oct 16, 2018
 *      Author: Raghavendra
 */

#ifndef CUSTOMTYPES_H_
#define CUSTOMTYPES_H_
#include <stdint.h>

#define VOID                        void
#define PUBLIC
#define SRVAPI
#define PROTECTED
#define LOCAL                       static
#define CONST                       const

#define AUDIO_CALIB_VER 				1
#define BT_A2DP_ANA_DAC_MUTE			0

typedef unsigned char               BOOL;
typedef unsigned int               UINT32;
typedef unsigned short             UINT16;
typedef int                        INT32;
typedef short                       INT16;
typedef unsigned char               UINT8;
typedef signed char                 INT8;
typedef void*                       PVOID;

typedef volatile unsigned char      REG8;
typedef volatile unsigned short     REG16;
typedef volatile unsigned int       REG32;

typedef enum
{
    /// MUTE
    DM_AUDIO_SPK_MUTE = 0,
    /// 0dB
    DM_AUDIO_SPK_0dB,
    /// 3dB
    DM_AUDIO_SPK_3dB,
    /// 6dB
    DM_AUDIO_SPK_6dB,
    /// 9dB
    DM_AUDIO_SPK_9dB,
    /// 12dB
    DM_AUDIO_SPK_12dB,
    /// 15dB
    DM_AUDIO_SPK_15dB,
    /// 18dB
    DM_AUDIO_SPK_18dB,

    DM_AUDIO_SPK_GAIN_QTY
} DM_SpeakerGain;

#define CMN_API 10
#define HVY_API 				( CMN_API << 16 )
#define HVY_API_CC_IN            ( HVY_API + 0x200 )
#define HVY_API_CC_OUT           ( HVY_API + 0x280 )
#define API_CC_STARTDTMF_REQ     ( HVY_API_CC_IN + 7    )
#define API_CC_STOPDTMF_REQ      ( HVY_API_CC_IN + 8    )

typedef struct
{
 uint8_t         TI         ;
 uint8_t          KeyPressed ;
} api_CcStartDTMFReq_t ;
#endif /* CUSTOMTYPES_H_ */
