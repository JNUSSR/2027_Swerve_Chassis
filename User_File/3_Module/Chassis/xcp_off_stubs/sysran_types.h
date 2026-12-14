#ifndef SSR_XCP_OFF_SYSRAN_TYPES_H
#define SSR_XCP_OFF_SYSRAN_TYPES_H

#include "../swerve_codegen/rtwtypes.h"

typedef enum
{
    SUBSYS_RAN_BC_DISABLE,
    SUBSYS_RAN_BC_ENABLE,
    SUBSYS_RAN_BC_DISABLE_TO_ENABLE,
    SUBSYS_RAN_BC_ENABLE_TO_DISABLE,
    SUBSYS_RAN_BC_ONE_SHOT
} SubSystemRanBCTransition;

typedef int8_T sysRanDType;

#define srClearBC(state)                                                      \
    do                                                                        \
    {                                                                         \
        SubSystemRanBCTransition prevState =                                  \
            (SubSystemRanBCTransition)(state);                                \
        SubSystemRanBCTransition newState = SUBSYS_RAN_BC_DISABLE;            \
        switch (prevState)                                                    \
        {                                                                     \
        case SUBSYS_RAN_BC_DISABLE:                                           \
            newState = SUBSYS_RAN_BC_DISABLE;                                 \
            break;                                                            \
        case SUBSYS_RAN_BC_ENABLE:                                            \
        case SUBSYS_RAN_BC_DISABLE_TO_ENABLE:                                 \
            newState = SUBSYS_RAN_BC_ENABLE_TO_DISABLE;                       \
            break;                                                            \
        case SUBSYS_RAN_BC_ENABLE_TO_DISABLE:                                \
        case SUBSYS_RAN_BC_ONE_SHOT:                                          \
            newState = SUBSYS_RAN_BC_DISABLE;                                 \
            break;                                                            \
        }                                                                     \
        (state) = (sysRanDType)newState;                                      \
    } while (0)

#define srUpdateBC(state)                                                     \
    do                                                                        \
    {                                                                         \
        SubSystemRanBCTransition prevState =                                  \
            (SubSystemRanBCTransition)(state);                                \
        switch (prevState)                                                    \
        {                                                                     \
        case SUBSYS_RAN_BC_DISABLE:                                           \
            (state) = SUBSYS_RAN_BC_DISABLE_TO_ENABLE;                        \
            break;                                                            \
        case SUBSYS_RAN_BC_ENABLE_TO_DISABLE:                                \
            (state) = SUBSYS_RAN_BC_ENABLE;                                   \
            break;                                                            \
        default:                                                              \
            break;                                                            \
        }                                                                     \
    } while (0)

#endif
