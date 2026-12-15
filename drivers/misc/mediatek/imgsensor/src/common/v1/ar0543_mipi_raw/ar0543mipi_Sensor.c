// SPDX-License-Identifier: GPL-2.0
/*
 * Minimal AR0543 placeholder driver to preserve exact vendor kdSensorList[]
 * slot indices on Acer One 8 T4-82L (stock slot [4]).
 */

#include "kd_camera_typedef.h"
#include "kd_imgsensor.h"
#include "kd_imgsensor_define.h"
#include "kd_imgsensor_errcode.h"

static kal_uint32 ar0543_open(void)
{
	return ERROR_SENSOR_CONNECT_FAIL;
}

static kal_uint32 ar0543_close(void)
{
	return ERROR_NONE;
}

static kal_uint32 ar0543_get_resolution(
	MSDK_SENSOR_RESOLUTION_INFO_STRUCT *sensor_resolution)
{
	return ERROR_NONE;
}

static kal_uint32 ar0543_get_info(
	enum MSDK_SCENARIO_ID_ENUM scenario_id,
	MSDK_SENSOR_INFO_STRUCT *sensor_info,
	MSDK_SENSOR_CONFIG_STRUCT *sensor_config_data)
{
	return ERROR_NONE;
}

static kal_uint32 ar0543_control(
	enum MSDK_SCENARIO_ID_ENUM scenario_id,
	MSDK_SENSOR_EXPOSURE_WINDOW_STRUCT *image_window,
	MSDK_SENSOR_CONFIG_STRUCT *sensor_config_data)
{
	return ERROR_NONE;
}

static kal_uint32 ar0543_feature_control(
	MSDK_SENSOR_FEATURE_ENUM feature_id,
	UINT8 *feature_para, UINT32 *feature_para_len)
{
	if (feature_id == SENSOR_FEATURE_CHECK_SENSOR_ID && feature_para)
		*(UINT32 *)feature_para = 0xFFFFFFFF;
	return ERROR_SENSOR_CONNECT_FAIL;
}

static struct SENSOR_FUNCTION_STRUCT sensor_func = {
	ar0543_open,
	ar0543_get_info,
	ar0543_get_resolution,
	ar0543_feature_control,
	ar0543_control,
	ar0543_close
};

UINT32 AR0543MIPI_RAW_SensorInit(struct SENSOR_FUNCTION_STRUCT **pfFunc)
{
	if (pfFunc != NULL)
		*pfFunc = &sensor_func;
	return ERROR_NONE;
}
