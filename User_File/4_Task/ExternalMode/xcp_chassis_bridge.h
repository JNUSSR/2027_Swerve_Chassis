#ifndef SSR_XCP_CHASSIS_BRIDGE_H
#define SSR_XCP_CHASSIS_BRIDGE_H

#include "SwerveControl.h"

#ifndef XCP_EXTMODE_EVENT_DECIMATION
#define XCP_EXTMODE_EVENT_DECIMATION 2U
#endif

void XcpChassisBridge_Start(SwerveController &controller);
void XcpChassisBridge_OnStep(double simulationTime);

#endif
