// --------------------------------------------------------------------------
//
// Copyright(C) 2007-2013
// Tamy Boubekeur
//                                                                            
// All rights reserved.                                                                                                        
//                                                                          
// --------------------------------------------------------------------------

#pragma once

#include <vector>
#include <map>
#include <iostream>
#include <fstream>
#include <cmath>
#include <algorithm>
#include <string>

#include "Vec3D.h"



// dalexiad (CERTH) additions
// ------------------------------------
#include "RGBDepthCameraParams.h"
#define MAX_NUM_OF_TEXTURE_IMAGES 5

#define RTMODEL_LEN 7

#include <boost/thread/mutex.hpp>
// ------------------------------------


namespace Nano3D {
	/// Buffer-based mesh object (OpenGL compliant). Constructors do not copy data, unless for the copy one of course.
	class Mesh {
	public:

		class Exception {
		public:
			inline Exception (const char * msg) : _msg (std::string ("[Mesh Exception]") + msg) {}
			inline Exception (std::string & msg) : _msg (std::string ("[Mesh Exception]") + msg) {}
			inline virtual ~Exception () {}
			inline const std::string & msg () const { return _msg; }
		private:
			std::string _msg;
		};

		/// A vertex iterator allowing to navigate the vertex buffer of the mesh.
		class VertexIterator {
		public:
			inline VertexIterator () : _index (0), _data (NULL) {}
			inline VertexIterator (unsigned int index, float * data) : _index (index), _data (data) {}
			inline virtual ~VertexIterator () {}
			inline bool operator!= (const VertexIterator & i) { return (i._index != _index || i._data != _data); }
			inline bool operator== (const VertexIterator & i) { return !(*this != i); }
			inline VertexIterator& operator++ () { _index++; return (*this); }
			inline VertexIterator& operator++ (int) { return (++(*this)); }
			inline operator unsigned int () const { return _index; }
		private:
			unsigned int _index;
			float * _data;
		};

		/// A triangle iterator allowing to navigate the index buffer of the mesh.
		class TriIterator {
		public:
			inline TriIterator () : _index (0), _data (NULL) {}
			inline TriIterator (unsigned int index, unsigned int * data) : _index (index), _data (data) {}
			inline virtual ~TriIterator () {}
			inline bool operator!= (const TriIterator & i) { return (i._index != _index || i._data != _data); }
			inline bool operator== (const TriIterator & i) { return !(*this != i); }
			inline TriIterator& operator++ () { _index++; return (*this); }
			inline TriIterator& operator++ (int) { return (++(*this)); }
			inline unsigned int & operator[] (unsigned int i) { return _data[3*_index+i]; }
		private:
			unsigned int _index;
			unsigned int * _data;
		};

		Mesh (const Mesh & m); 
		Mesh (); 
		Mesh (unsigned int numV, float * V); 
		Mesh (unsigned int numV, float * V, unsigned int numT, unsigned int * T);
     
		inline virtual ~Mesh () { clear (); }
		Mesh& operator= (const Mesh & m);
		inline float * vertices () { return _V; }
		inline const float * vertices () const { return _V; }
		inline unsigned int numV () const { return _numV; }
		inline unsigned int * triangles () { return _T; }
		inline const unsigned int * triangles () const { return _T; }
		inline unsigned int numT () const { return _numT; }
		void clear ();
		void clearVertices ();
		void clearTriangles ();

		// Direct data modification (no copy). Careful, memory to be managed manually
		void init (unsigned int numV, float * V, unsigned int numT, unsigned int * T, bool copyData, bool clearFirst,bool lock);
		void init (unsigned int numV, float * V, unsigned int numT, unsigned int * T, bool copyData, bool clearFirst);
		void init (const Mesh & m, bool copyData, bool clearFirst) {init (m._numV, m._V, m._numT, m._T, copyData, clearFirst); }
		void init (const Mesh & m, bool copyData, bool clearFirst,bool lock) {init (m._numV, m._V, m._numT, m._T, copyData, clearFirst, lock); }
		// Direct data modification (no copy). Careful, memory to be managed manually

		// Attribute access
		Vec3Df pos (unsigned int index) const { return Vec3Df (_V[9*index], _V[9*index + 1], _V[9*index + 2]); }
		Vec3Df normal (unsigned int index) const { return Vec3Df (_V[9*index+3], _V[9*index + 4], _V[9*index + 5]); }
		Vec3Df color (unsigned int index) const { return Vec3Df (_V[9*index + 6], _V[9*index + 7], _V[9*index + 8]); }
		void setPos (unsigned int index, const Vec3Df & pos) { for (unsigned int i = 0; i < 3; i++) _V[9*index+i] = pos[i];}
		void setNormal (unsigned int index, const Vec3Df & normal) { for (unsigned int i = 0; i < 3; i++) _V[9*index+3+i] = normal[i];}
		void setColor (unsigned int index, const Vec3Df & color) { for (unsigned int i = 0; i < 3; i++) _V[9*index+6+i] = color[i];}

		// Iterators
		VertexIterator makeVertexIterator (unsigned int index) const { return VertexIterator (index, _V); }
		VertexIterator beginVertexIterator () const { return VertexIterator (0, _V); }
		VertexIterator endVertexIterator () const { return VertexIterator (_numV, _V); }
		TriIterator makeTriIterator (unsigned int index) const { return TriIterator (index, _T); }
		TriIterator beginTriIterator () const { return TriIterator (0, _T); }
		TriIterator endTriIterator () const { return TriIterator (_numT, _T); }

		// Operators
		/// Recompute the normal of each vertex based in its incident faces, uniformly (w = 0), based on areas (w = 1) or angles (w = 2).
		void recomputeSmoothVertexNormals (unsigned int w);
		/// Gather, for each vertex i, the list of its 1-ring neighbors in oneRing[i]
		void collectOneRing (std::vector<std::vector<unsigned int> > & oneRing) const;
		void normalizeVertexNormals ();
		/// Compute the bounding sphere of the mesh.
		void computeAveragePosAndRadius (Vec3Df & center, float & radius) const;
		/// Scale the vertex buffer to the unit [-1,1] cube.
		void scaleToUnitBox (Vec3Df & center, float & scaleToUnit);
	
		static void normalize_mesh_colors(Nano3D::Mesh *m, float norm_factor){
				float* coords = m->vertices() + 6;
				for(unsigned int i=0; i< m->numV();i++, coords+=6){
					*coords = norm_factor * (*coords); 
					*coords = *coords >= 0 ? *coords  : 0; 
					*coords = *coords > 255 ? 255 :  *coords; 
					coords++;
					*coords = norm_factor * (*coords); 
					*coords = *coords >= 0 ? *coords  : 0; 
					*coords = *coords > 255 ? 255 :  *coords; 
					coords++;
					*coords = norm_factor * (*coords); 
					*coords = *coords >= 0 ? *coords  : 0; 
					*coords = *coords > 255 ? 255 :  *coords; 
					coords++;
				}
		};
	
	private:
		unsigned int _numV;
		float * _V;
		unsigned int _numT;
		unsigned int * _T;


		// dalexiad (CERTH) additions 
		// ------------------------------------------------------------------------------------------------------------
	public:
			//Texture images related
		inline unsigned int getNumOfTextureImages(){return m_numOfImages;};
		inline bool hasTextureImages(){return m_numOfImages>0;};
		void setTextureImage(unsigned char* inputImage, unsigned int imNx, unsigned int imNy, unsigned int texImageID);
		void setTextureImage(unsigned char* inputImage, unsigned int imNx, unsigned int imNy, unsigned int texImageID, bool lock);

		unsigned char* getTextureImage(unsigned int texImageID, unsigned int &imNx, unsigned int &imNy);
		void GetUVTextureMappingCoords(unsigned int texID, unsigned int triangleID, float* u, float* v);

		void SetRGBDepthCameraParams(unsigned int texID, const CRGBDepthCameraParams & params);
		void SetRGBDepthCameraParams(unsigned int texID, const CRGBDepthCameraParams & params,bool lock);
		CRGBDepthCameraParams* getRGBDepthCameraParams(unsigned int paramsID);

		inline void Lock() const {m_Mutex.lock();}
		inline void UnLock() const {m_Mutex.unlock();}

		float* getRotationTranslationModel();
		void setRotationTranslationModel(const float* RTmodel);

		void rotateMeshAroundY(float rotAngle);
		void MoveMeshForwardBackward(float distance);
		void MoveMeshUpDown(float distance);
		void MoveMeshForCalibration(float dZ0);

		long long getCaptureTimestamp() const;
		void setCaptureTimestamp(long long ts);

	private:	
		//Texture images		
		unsigned int m_numOfImages;
		unsigned int m_imNx;
		unsigned int m_imNy;
		unsigned char* m_image[MAX_NUM_OF_TEXTURE_IMAGES];

		long long m_CaptureTimestamp;

		void clearTextureImages();
			//UV texture mapping related
		CRGBDepthCameraParams m_RGBDepthCameraParams[MAX_NUM_OF_TEXTURE_IMAGES];

		float m_RotationTranslationModel[RTMODEL_LEN];

		mutable boost::mutex m_Mutex;		//For locking-unlocking the object while reading/writing the shared memory between multiple threads
		// ---------------------------------------------------------------------------------------------------------------------------------------------------------------


		void copyImages(Mesh& m);
		void copyImages(Mesh& m, bool lock);
	};
}
