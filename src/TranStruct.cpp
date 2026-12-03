/**
	TranStruct.cpp

	Class for serialization - deserialization of transcoding framebuffer.

	@author Petros Drakoulis
*/

#include "TranStruct.h"
#include <cstring>

void TranStruct::serialize(
	std::vector<char>&						framebuffer,
	TranStats&								stats,
	std::shared_ptr<ImageTranscoder>& 		img_codec,
	std::shared_ptr<MeshTranscoder>& 		mesh_codec,
	bool									compress_mesh,
	bool									compress_textures
) {
	if (compress_textures)
	{
		// Compress and resize images.
		
		this->compressed_images.resize(this->nImages);
		for (int i = 0; i < this->nImages; i++)
		{
			img_codec->encode(this->images[i], this->gpu_images[i], this->gpu_images_alpha_channel[i], this->compressed_images[i], this->images_w, this->images_h, stats, i);
		}
		
		this->images_type = img_codec->getType();
		
		// Resized data updates.
		
		if (img_codec->downscaling_factor != 1.0)
		{
			this->images_w *= img_codec->downscaling_factor;
			this->images_h *= img_codec->downscaling_factor;
			for (int i = 0; i < this->nImages; i++)
			{
				this->camera_params[i].I_color[0] *= img_codec->downscaling_factor;
				this->camera_params[i].I_color[2] *= img_codec->downscaling_factor;
				this->camera_params[i].I_color[4] *= img_codec->downscaling_factor;
				this->camera_params[i].I_color[5] *= img_codec->downscaling_factor;
			}
		}
	}

	if (compress_mesh)
	{
		// Compress mesh.

		mesh_codec->encode(this->coords, this->indices, this->v1, this->v2, this->w, this->compressed_mesh, stats);
		this->nV = this->coords.size() / 3;
		this->nT = this->indices.size() / 3;
		this->mesh_codec = mesh_codec->getType();
	}

	// Placehold output framebuffer.

	unsigned int total_compressed_img_size = 0;
	for (int i = 0; i < this->nImages; i++)
		total_compressed_img_size += sizeof(compressed_img_size_t) + this->compressed_images[i].size();

	framebuffer.resize	(
						sizeof(this->timestamp) +
						sizeof(this->nImages) +
						sizeof(this->images_w) +
						sizeof(this->images_h) +
						sizeof(this->nV) +
						sizeof(this->nT) +
						sizeof(this->mesh_codec) +
						sizeof(this->has_normals) +
						sizeof(this->has_attributes) +
						unused_future_bytes +
						sizeof(compressed_mesh_size_t) +
						this->compressed_mesh.size() +
						sizeof(this->images_type) +
						total_compressed_img_size +
						this->nImages * sizeof(CameraParams)
						);

	
	//// Serialization.

	uint32_t current_byte = 0;

	memcpy(&framebuffer[current_byte],			&this->timestamp,				sizeof(this->timestamp));
	current_byte +=																sizeof(this->timestamp);

	memcpy(&framebuffer[current_byte],			&this->nImages,					sizeof(this->nImages));
	current_byte +=																sizeof(this->nImages);

	memcpy(&framebuffer[current_byte],			&this->images_w,				sizeof(this->images_w));
	current_byte +=																sizeof(this->images_w);

	memcpy(&framebuffer[current_byte],			&this->images_h,				sizeof(this->images_h));
	current_byte +=																sizeof(this->images_h);

	memcpy(&framebuffer[current_byte],			&this->nV,						sizeof(this->nV));
	current_byte +=																sizeof(this->nV);

	memcpy(&framebuffer[current_byte],			&this->nT,						sizeof(this->nT));
	current_byte +=																sizeof(this->nT);

	memcpy(&framebuffer[current_byte],			&this->mesh_codec,				sizeof(this->mesh_codec));
	current_byte +=																sizeof(this->mesh_codec);

	memcpy(&framebuffer[current_byte],			&this->has_normals,				sizeof(this->has_normals));
	current_byte +=																sizeof(this->has_normals);

	memcpy(&framebuffer[current_byte],			&this->has_attributes,			sizeof(this->has_attributes));
	current_byte +=																sizeof(this->has_attributes);

	current_byte +=																unused_future_bytes;

	compressed_mesh_size_t compressed_mesh_size = this->compressed_mesh.size();
	memcpy(&framebuffer[current_byte],			&compressed_mesh_size,			sizeof(compressed_mesh_size));
	current_byte +=																sizeof(compressed_mesh_size);

	memcpy(&framebuffer[current_byte],			this->compressed_mesh.data(),	this->compressed_mesh.size());
	current_byte +=																this->compressed_mesh.size();

	memcpy(&framebuffer[current_byte],			&this->images_type,				sizeof(this->images_type));
	current_byte +=																sizeof(this->images_type);

	for (int i = 0; i < this->nImages; i++)
	{
		compressed_img_size_t compressed_img_size = this->compressed_images[i].size();
		memcpy(&framebuffer[current_byte],		&compressed_img_size,			sizeof(compressed_img_size));
		current_byte +=															sizeof(compressed_img_size);

		memcpy(&framebuffer[current_byte],		this->compressed_images[i].data(),	compressed_img_size);
		current_byte +=																compressed_img_size;
	}

	this->camera_params.resize(this->nImages);
	for (int i = 0; i < this->camera_params.size(); i++)
	{
		int j;
		for (j = 0; j < E_rotation_size; j++)
		{
			memcpy(&framebuffer[current_byte],	&this->camera_params[i].E_rotation[j],			sizeof(this->camera_params[i].E_rotation[j]));
			current_byte +=																		sizeof(this->camera_params[i].E_rotation[j]);
		}

		for (j = 0; j < E_translation_size; j++)
		{
			memcpy(&framebuffer[current_byte],	&this->camera_params[i].E_translation[j],		sizeof(this->camera_params[i].E_translation[j]));
			current_byte +=																		sizeof(this->camera_params[i].E_translation[j]);
		}

		for (j = 0; j < I_depth_size; j++)
		{
			memcpy(&framebuffer[current_byte],	&this->camera_params[i].I_depth[j],				sizeof(this->camera_params[i].I_depth[j]));
			current_byte +=																		sizeof(this->camera_params[i].I_depth[j]);
		}

		for (j = 0; j < I_color_size; j++)
		{
			memcpy(&framebuffer[current_byte],	&this->camera_params[i].I_color[j],				sizeof(this->camera_params[i].I_color[j]));
			current_byte +=																		sizeof(this->camera_params[i].I_color[j]);
		}

		for (j = 0; j < I_distortion_color_size; j++)
		{
			memcpy(&framebuffer[current_byte],	&this->camera_params[i].I_distortion_color[j],	sizeof(this->camera_params[i].I_distortion_color[j]));
			current_byte +=																		sizeof(this->camera_params[i].I_distortion_color[j]);
		}

		for (j = 0; j < I_rotation_size; j++)
		{
			memcpy(&framebuffer[current_byte],	&this->camera_params[i].I_rotation[j],			sizeof(this->camera_params[i].I_rotation[j]));
			current_byte +=																		sizeof(this->camera_params[i].I_rotation[j]);
		}

		for (j = 0; j < I_translation_size; j++)
		{
			memcpy(&framebuffer[current_byte],	&this->camera_params[i].I_translation[j],		sizeof(this->camera_params[i].I_translation[j]));
			current_byte +=																		sizeof(this->camera_params[i].I_translation[j]);
		}

		memcpy(&framebuffer[current_byte],		&this->camera_params[i].has_RGBdistortion,		sizeof(this->camera_params[i].has_RGBdistortion));
		current_byte +=																			sizeof(this->camera_params[i].has_RGBdistortion);

		memcpy(&framebuffer[current_byte],		&this->camera_params[i].has_RGBdepthRT,			sizeof(this->camera_params[i].has_RGBdepthRT));
		current_byte +=																			sizeof(this->camera_params[i].has_RGBdepthRT);
	}
}

void TranStruct::deserialize(
	const std::vector<char>& 				framebuffer,
	TranStats&								stats,
	std::shared_ptr<ImageTranscoder>& 		img_codec,
	std::shared_ptr<MeshTranscoder>&		mesh_codec,
	bool									output_images_alpha_channel,
	bool									decompress_mesh,
	bool									decompress_textures
) {
	//// Deserialization.

	uint32_t current_byte = 0;

	memcpy(&this->timestamp,					&framebuffer[current_byte],		sizeof(this->timestamp));
	current_byte +=																sizeof(this->timestamp);

	memcpy(&this->nImages,						&framebuffer[current_byte],		sizeof(this->nImages));
	current_byte +=																sizeof(this->nImages);

	memcpy(&this->images_w,						&framebuffer[current_byte],		sizeof(this->images_w));
	current_byte +=																sizeof(this->images_w);

	memcpy(&this->images_h,						&framebuffer[current_byte],		sizeof(this->images_h));
	current_byte +=																sizeof(this->images_h);

	memcpy(&this->nV,							&framebuffer[current_byte],		sizeof(this->nV));
	current_byte +=																sizeof(this->nV);

	memcpy(&this->nT,							&framebuffer[current_byte],		sizeof(this->nT));
	current_byte +=																sizeof(this->nT);

	memcpy(&this->mesh_codec,					&framebuffer[current_byte],		sizeof(this->mesh_codec));
	current_byte +=																sizeof(this->mesh_codec);

	memcpy(&this->has_normals,					&framebuffer[current_byte],		sizeof(this->has_normals));
	current_byte +=																sizeof(this->has_normals);

	memcpy(&this->has_attributes,				&framebuffer[current_byte],		sizeof(this->has_attributes));
	current_byte +=																sizeof(this->has_attributes);

	current_byte +=																unused_future_bytes;

	compressed_mesh_size_t compressed_mesh_size;
	memcpy(&compressed_mesh_size,				&framebuffer[current_byte],		sizeof(compressed_mesh_size));
	current_byte +=																sizeof(compressed_mesh_size);

	this->compressed_mesh.resize(compressed_mesh_size);
	memcpy(this->compressed_mesh.data(),		&framebuffer[current_byte],		this->compressed_mesh.size());
	current_byte +=																this->compressed_mesh.size();

	memcpy(&this->images_type,					&framebuffer[current_byte],		sizeof(this->images_type));
	current_byte +=																sizeof(this->images_type);

	this->compressed_images.resize(this->nImages);
	for (int i = 0; i < this->nImages; i++)
	{
		compressed_img_size_t next_img_size;
		memcpy(&next_img_size,					&framebuffer[current_byte],		sizeof(next_img_size));
		current_byte +=															sizeof(next_img_size);

		this->compressed_images[i].resize(next_img_size);
		memcpy(this->compressed_images[i].data(),	&framebuffer[current_byte],		this->compressed_images[i].size());
		current_byte +=																this->compressed_images[i].size();
	}

	this->camera_params.resize(this->nImages);
	for (int i = 0; i < this->camera_params.size(); i++)
	{
		int j;
		for (j = 0; j < E_rotation_size; j++)
		{
			memcpy(&this->camera_params[i].E_rotation[j],			&framebuffer[current_byte],		sizeof(this->camera_params[i].E_rotation[j]));
			current_byte +=																			sizeof(this->camera_params[i].E_rotation[j]);
		}

		for (j = 0; j < E_translation_size; j++)
		{
			memcpy(&this->camera_params[i].E_translation[j],		&framebuffer[current_byte],		sizeof(this->camera_params[i].E_translation[j]));
			current_byte +=																			sizeof(this->camera_params[i].E_translation[j]);
		}

		for (j = 0; j < I_depth_size; j++)
		{
			memcpy(&this->camera_params[i].I_depth[j],				&framebuffer[current_byte],		sizeof(this->camera_params[i].I_depth[j]));
			current_byte +=																			sizeof(this->camera_params[i].I_depth[j]);
		}

		for (j = 0; j < I_color_size; j++)
		{
			memcpy(&this->camera_params[i].I_color[j],				&framebuffer[current_byte],		sizeof(this->camera_params[i].I_color[j]));
			current_byte +=																			sizeof(this->camera_params[i].I_color[j]);
		}

		for (j = 0; j < I_distortion_color_size; j++)
		{
			memcpy(&this->camera_params[i].I_distortion_color[j],	&framebuffer[current_byte],		sizeof(this->camera_params[i].I_distortion_color[j]));
			current_byte +=																			sizeof(this->camera_params[i].I_distortion_color[j]);
		}

		for (j = 0; j < I_rotation_size; j++)
		{
			memcpy(&this->camera_params[i].I_rotation[j],			&framebuffer[current_byte],		sizeof(this->camera_params[i].I_rotation[j]));
			current_byte +=																			sizeof(this->camera_params[i].I_rotation[j]);
		}

		for (j = 0; j < I_translation_size; j++)
		{
			memcpy(&this->camera_params[i].I_translation[j],		&framebuffer[current_byte],		sizeof(this->camera_params[i].I_translation[j]));
			current_byte +=																			sizeof(this->camera_params[i].I_translation[j]);
		}

		memcpy(&this->camera_params[i].has_RGBdistortion,			&framebuffer[current_byte],		sizeof(this->camera_params[i].has_RGBdistortion));
		current_byte +=																				sizeof(this->camera_params[i].has_RGBdistortion);

		memcpy(&this->camera_params[i].has_RGBdepthRT,				&framebuffer[current_byte],		sizeof(this->camera_params[i].has_RGBdepthRT));
		current_byte +=																				sizeof(this->camera_params[i].has_RGBdepthRT);
	}

	if (decompress_mesh)
	{
		// Automatic mesh codec selection.
		
		if (!mesh_codec || this->mesh_codec != mesh_codec->getType())
		{
			if (this->mesh_codec == mesh_codec_type::CTM)
				mesh_codec = std::make_shared<OpenctmTranscoderExtra>();
			else if (this->mesh_codec == mesh_codec_type::DRACO)
				mesh_codec = std::make_shared<DracoTranscoderExtra>();
			else if (this->mesh_codec == mesh_codec_type::CORTO)
				mesh_codec = std::make_shared<CortoTranscoderExtra>();
		}

		// Decompress mesh.

		mesh_codec->decode(this->compressed_mesh, this->coords, this->indices, this->v1, this->v2, this->w, stats);
	}
	
	if (decompress_textures)
	{
		// TODO Automatic textures codec selection. Better when there is also a CPU video codec.
	
		// Decompress images.

		this->images.resize(this->nImages);
		this->gpu_images.resize(this->nImages);
		this->gpu_images_alpha_channel.resize(this->nImages);
		for (int i = 0; i < this->nImages; i++)
			img_codec->decode(compressed_images[i], this->images[i], this->gpu_images[i], this->gpu_images_alpha_channel[i], this->images_w, this->images_h, stats, i, output_images_alpha_channel);
	}
}