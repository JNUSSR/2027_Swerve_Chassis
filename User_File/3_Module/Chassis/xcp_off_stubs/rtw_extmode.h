#ifndef SSR_XCP_OFF_RTW_EXTMODE_H
#define SSR_XCP_OFF_RTW_EXTMODE_H

#include "../swerve_codegen/rtwtypes.h"

typedef struct _RTWExtModeInfo_tag RTWExtModeInfo;

struct _RTWExtModeInfo_tag
{
    void *subSysActiveVectorAddr;
    uint32_T *checksumsPtr;
    const void **mdlMappingInfoPtr;
    void *tPtr;
    int32_T tFinalTicks;
};

#define rteiSetSubSystemActiveVectorAddresses(E, addr) \
    ((E)->subSysActiveVectorAddr = ((void *)(addr)))
#define rteiSetModelMappingInfoPtr(E, mip) ((E)->mdlMappingInfoPtr = (mip))
#define rteiSetChecksumsPtr(E, cp) ((E)->checksumsPtr = (cp))
#define rteiSetTPtr(E, p) ((E)->tPtr = (p))

#endif
