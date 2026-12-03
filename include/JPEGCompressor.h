
#pragma once

#include "BufferRef.h"

struct Image
{
        int width;
        int height;
        Buffer<unsigned char> data;
};

struct JPEGCompressorImpl;

class JPEGCompressor
{
public:

        JPEGCompressor();
        ~JPEGCompressor();

        BufferRef<unsigned char> compressImage(const Image& image);
        BufferRef<unsigned char> compressImage(const unsigned char* Image, int resX, int
                resY);


        Image& decompressImage(const BufferRef<unsigned char>& jpegBuffer);
        Image& decompressImage(const unsigned char* jpegBuffer, unsigned long
                bufferSizeInBytes);
		Image& decompressImageAlphaChannel(const unsigned char* jpegBuffer, unsigned long
                bufferSizeInBytes);

        unsigned int getCompressionQuality() const;
        void setCompressionQuality(unsigned int q);

private:

        JPEGCompressorImpl * m_pImpl;
};
