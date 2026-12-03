/**
	CameraParams.h

	Struct for holding camera intrinsics and extrinsics.

	@author Petros Drakoulis
*/

#pragma once

#define E_rotation_size 9
#define E_translation_size 3
#define I_depth_size 9
#define I_color_size 9
#define I_distortion_color_size 5
#define I_rotation_size 9
#define I_translation_size 3

struct CameraParams
{
	float									E_rotation[E_rotation_size];
	float									E_translation[E_translation_size];
	float									I_depth[I_depth_size];
	float									I_color[I_color_size];
	float									I_distortion_color[I_distortion_color_size];
	float									I_rotation[I_rotation_size];
	float									I_translation[I_translation_size];
	int										has_RGBdistortion;
	int										has_RGBdepthRT;
};