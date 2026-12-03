/**
	TranStruct.h

	Class for serialization - deserialization of transcoding framebuffer.

	@author Petros Drakoulis
*/

#pragma once

#include <vector>
#include "CameraParams.h"
#include "mesh_codec_type.h"
#include "images_comp_type.h"
#include "ImageTranscoder.h"
#include "MeshTranscoder.h"
#include "CortoTranscoder.h"
#include "DracoTranscoder.h"
#include "OpenctmTranscoder.h"
#include "CortoTranscoderExtra.h"
#include "DracoTranscoderExtra.h"
#include "OpenctmTranscoderExtra.h"
#include "ImageIO.h"

#define unused_future_bytes 40

typedef unsigned int compressed_mesh_size_t;
typedef unsigned int compressed_img_size_t;
typedef unsigned int nV_t;
typedef unsigned int nT_t;

class TranStruct final
{
public:
	long long											timestamp;
	unsigned int										nImages;
	unsigned int										images_w;
	unsigned int										images_h;
	nV_t												nV;
	nT_t												nT;
	mesh_codec_type										mesh_codec;
	int													has_normals;
	int													has_attributes;
	std::vector<unsigned char>							compressed_mesh;
	std::vector<float>									coords;
	std::vector<uint32_t>								indices;
	std::vector<float>									v1;
	std::vector<float>									v2;
	std::vector<float>									w;
	images_comp_type									images_type;
	std::vector<std::vector<unsigned char>>				compressed_images;
	std::vector<std::vector<unsigned char>>				images;
	std::vector<std::shared_ptr<npp::ImageNPP_8u_C3>>	gpu_images;
	std::vector<std::shared_ptr<npp::ImageNPP_8u_C4>>	gpu_images_alpha_channel;
	std::vector<CameraParams>							camera_params;

	TranStruct() {} // Default constructor.
	
	TranStruct(const TranStruct& copyFrom) // Copy Constructor.
	{
		this->timestamp = copyFrom.timestamp;
		this->nImages = copyFrom.nImages;
		this->images_w = copyFrom.images_w;
		this->images_h = copyFrom.images_h;
		this->nV = copyFrom.nV;
		this->nT = copyFrom.nT;
		this->mesh_codec = copyFrom.mesh_codec;
		this->has_normals = copyFrom.has_normals;
		this->has_attributes = copyFrom.has_attributes;
		this->compressed_mesh = copyFrom.compressed_mesh;
		this->coords = copyFrom.coords;
		this->indices = copyFrom.indices;
		this->v1 = copyFrom.v1;
		this->v2 = copyFrom.v2;
		this->w = copyFrom.w;
		this->images_type = copyFrom.images_type;
		this->compressed_images = copyFrom.compressed_images; // Shallow copy (1).
		this->images = copyFrom.images; // Shallow copy (2).
		this->gpu_images = copyFrom.gpu_images; // Shallow copy (3).
		this->gpu_images_alpha_channel = copyFrom.gpu_images_alpha_channel; // Shallow copy (4).
		this->camera_params = copyFrom.camera_params;

		// Deep copy (1).
		for (int i = 0; i < this->compressed_images.size(); i++)
			this->compressed_images[i] = copyFrom.compressed_images[i];
		
		// Deep copy (2).
		for (int i = 0; i < this->images.size(); i++)
			this->images[i] = copyFrom.images[i];
		
#ifdef USE_GPU
		// Deep copy (3).
		for (int i = 0; i < this->gpu_images.size(); i++)
		{
			if (copyFrom.gpu_images[i])
			{
				this->gpu_images[i] = std::make_shared<npp::ImageNPP_8u_C3>(copyFrom.images_w, copyFrom.images_h, false);
				cudaMemcpy(this->gpu_images[i]->data(0, 0), copyFrom.gpu_images[i]->data(0, 0), copyFrom.gpu_images[i]->pitch() * copyFrom.images_h, cudaMemcpyDeviceToDevice);
			}
		}
		
		// Deep copy (4).
		for (int i = 0; i < this->gpu_images_alpha_channel.size(); i++)
		{
			if (copyFrom.gpu_images_alpha_channel[i])
			{
				this->gpu_images_alpha_channel[i] = std::make_shared<npp::ImageNPP_8u_C4>(copyFrom.images_w, copyFrom.images_h, false);
				cudaMemcpy(this->gpu_images_alpha_channel[i]->data(0, 0), copyFrom.gpu_images_alpha_channel[i]->data(0, 0), copyFrom.gpu_images_alpha_channel[i]->pitch() * copyFrom.images_h, cudaMemcpyDeviceToDevice);
			}
		}
#endif
	}

	~TranStruct() {}

	// Notes: If you want to keep the mesh or images component of another transtruct instance, just do not pass an Image/MeshTranscoder codec object to this function.
	void serialize(
		std::vector<char>&						framebuffer,
		TranStats&								stats,
		std::shared_ptr<ImageTranscoder>& 		img_codec,
		std::shared_ptr<MeshTranscoder>& 		mesh_codec,
		bool									compress_mesh = true,
		bool									compress_textures = true
	);

	void deserialize(
		const std::vector<char>& 				framebuffer,
		TranStats&								stats,
		std::shared_ptr<ImageTranscoder>& 		img_codec,
		std::shared_ptr<MeshTranscoder>&		mesh_codec,
		bool									output_images_alpha_channel,
		bool									decompress_mesh = true,
		bool									decompress_textures = true
	);
	
	void copyMeshFrom(const TranStruct& copyFrom)
	{
		this->nV = copyFrom.nV;
		this->nT = copyFrom.nT;
		this->mesh_codec = copyFrom.mesh_codec;
		this->has_normals = copyFrom.has_normals;
		this->has_attributes = copyFrom.has_attributes;
		this->compressed_mesh = copyFrom.compressed_mesh;
		this->coords = copyFrom.coords;
		this->indices = copyFrom.indices;
		this->v1 = copyFrom.v1;
		this->v2 = copyFrom.v2;
		this->w = copyFrom.w;
	}
	
	void copyTexturesFrom(const TranStruct& copyFrom)
	{
		this->nImages = copyFrom.nImages;
		this->images_w = copyFrom.images_w;
		this->images_h = copyFrom.images_h;
		this->images_type = copyFrom.images_type;
		this->compressed_images = copyFrom.compressed_images; // Shallow copy (1).
		this->images = copyFrom.images; // Shallow copy (2).
		this->gpu_images = copyFrom.gpu_images; // Shallow copy (3).
		this->gpu_images_alpha_channel = copyFrom.gpu_images_alpha_channel; // Shallow copy (4).
		this->camera_params = copyFrom.camera_params;
		
		// Deep copy (1).
		for (int i = 0; i < this->compressed_images.size(); i++)
			this->compressed_images[i] = copyFrom.compressed_images[i];
		
		// Deep copy (2).
		for (int i = 0; i < this->images.size(); i++)
			this->images[i] = copyFrom.images[i];
		
#ifdef USE_GPU
		// Deep copy (3).
		for (int i = 0; i < this->gpu_images.size(); i++)
		{
			if (copyFrom.gpu_images[i])
			{
				this->gpu_images[i] = std::make_shared<npp::ImageNPP_8u_C3>(copyFrom.images_w, copyFrom.images_h, false);
				cudaMemcpy(this->gpu_images[i]->data(0, 0), copyFrom.gpu_images[i]->data(0, 0), copyFrom.gpu_images[i]->pitch() * copyFrom.images_h, cudaMemcpyDeviceToDevice);
			}
		}
		
		// Deep copy (4).
		for (int i = 0; i < this->gpu_images_alpha_channel.size(); i++)
		{
			if (copyFrom.gpu_images_alpha_channel[i])
			{
				this->gpu_images_alpha_channel[i] = std::make_shared<npp::ImageNPP_8u_C4>(copyFrom.images_w, copyFrom.images_h, false);
				cudaMemcpy(this->gpu_images_alpha_channel[i]->data(0, 0), copyFrom.gpu_images_alpha_channel[i]->data(0, 0), copyFrom.gpu_images_alpha_channel[i]->pitch() * copyFrom.images_h, cudaMemcpyDeviceToDevice);
			}
		}
#endif
	}
};