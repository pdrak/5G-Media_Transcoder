// --------------------------------------------------------------------------
//
// Copyright(C) 2007-2013
// Tamy Boubekeur
//
// All rights reserved.
//
// --------------------------------------------------------------------------
   
#include "Mesh.h"
#include <algorithm>
#include <cstring>

using namespace std;
using namespace Nano3D;

static const Vec3Df VERTEX_DEFAULT_COLOR = Vec3Df (0.6f, 0.6f, 0.6f);

void Mesh::init (unsigned int numV,
	float * V,
	unsigned int numT,
	unsigned int * T,
	bool copyData,
	bool clearFirst) 
{
	init(numV,V,numT,T,copyData,clearFirst,false);
}

 void Mesh::init(unsigned int numV,
                 float * V,
                 unsigned int numT,
                 unsigned int * T,
                 bool copyData,
                 bool clearFirst, bool lock) 
{
	if(lock)
		Lock();

    if (clearFirst)
        clear ();
    _numV = numV;
    _numT = numT;
    if (copyData) {
        _V = new float [9*_numV];
        memcpy (_V, V, 9*_numV*sizeof (float));
        _T = new unsigned int [3*_numT];
        memcpy (_T, T, 3*_numT*sizeof (unsigned int));
    } else {
        _V = V;
        _T = T;
    }


	// dalexiad (CERTH) additions
	// ------------------------------------
	m_numOfImages=0;
	for (unsigned int n=0;n<MAX_NUM_OF_TEXTURE_IMAGES;n++)
		m_image[n]=0;
	// ------------------------------------

	if(lock)
		UnLock();
}

void Mesh::clear () {

    clearVertices ();
    clearTriangles ();

	// dalexiad (CERTH) additions
	// ------------------------------------
	clearTextureImages();
	// ------------------------------------
}

void Mesh::clearVertices () {
    if (_V != NULL)
        delete [] _V;
    _numV = 0;
	_V = NULL;
}

void Mesh::clearTriangles () {
    if (_T != NULL)
        delete [] _T;
    _numT = 0;
	_T = NULL;
}

void Mesh::recomputeSmoothVertexNormals (unsigned int normWeight) {
    vector<Vec3Df> triangleNormals;
    for (TriIterator it = beginTriIterator (); it != endTriIterator (); it++) {
        Vec3Df e01 (pos (it[1]) - pos (it[0]));
        Vec3Df e02 (pos (it[2]) - pos (it[0]));
        Vec3Df n (Vec3Df::crossProduct (e01, e02));
        n.normalize ();
        triangleNormals.push_back (n);
    }
    for (VertexIterator it = beginVertexIterator (); it != endVertexIterator (); it++)
        setNormal (it, Vec3Df (0.0, 0.0, 0.0));
    vector<Vec3Df>::iterator itNormal = triangleNormals.begin ();
    for (TriIterator it = beginTriIterator (); it != endTriIterator (); it++, itNormal++)
        for (unsigned int  j = 0; j < 3; j++) {
            VertexIterator vj = makeVertexIterator(it[j]);
            float w = 1.0; // uniform weights
            Vec3Df e0 = pos (it[(j+1)%3]) - pos (it[j]);
            Vec3Df e1 = pos (it[(j+2)%3]) - pos (it[j]);
            if (normWeight == 1) { // area weight
                w = static_cast<float>(Vec3Df::crossProduct (e0, e1).getLength () / 2.0);
            } else if (normWeight == 2) { // angle weight
                e0.normalize ();
                e1.normalize ();
                w = static_cast<float>((2.0 - (Vec3Df::dotProduct (e0, e1) + 1.0)) / 2.0);
            } 
            if (w <= 0.0)
                continue;
            setNormal (vj, normal (it[j]) + (*itNormal) * w);
        }
    normalizeVertexNormals ();
}

void Mesh::normalizeVertexNormals () {
    for (VertexIterator i = beginVertexIterator (); i != endVertexIterator (); i++) {
        Vec3Df n = normal (i);
        if (n != Vec3Df (0.0, 0.0, 0.0)) {
            n.normalize ();
            setNormal (i, n);
        }
    }
}

void Mesh::computeAveragePosAndRadius (Vec3Df & center,
                                       float & radius) const {
    center = Vec3Df (0.0, 0.0, 0.0);
    for (unsigned int i = 0; i < _numV; i++)
        center += pos (i);
    center /= float (_numV);
    radius = 0.0;
    for (unsigned int i = 0; i < _numV; i++) {
        float vDistance = Vec3Df::distance (center, pos (i));
        if (vDistance > radius)
            radius = vDistance;
    }
}

void Mesh::scaleToUnitBox (Vec3Df & center,
                           float & scaleToUnit) {
    computeAveragePosAndRadius (center, scaleToUnit);
    for (unsigned int i = 0; i < _numV; i++)
        setPos (i, Vec3Df::segment (center, pos (i)) / scaleToUnit);
}

void Mesh::collectOneRing (vector<vector<unsigned int> > & oneRing) const {
    oneRing.resize (_numV);
    for (unsigned int i = 0; i < _numT; i++) {
        Mesh::TriIterator ti = makeTriIterator (i);
        for (unsigned int j = 0; j < 3; j++) {
            unsigned int vj = ti[j];
            for (unsigned int k = 1; k < 3; k++) {
                unsigned int vk = ti[(j+k)%3];
                if (find (oneRing[vj].begin (), oneRing[vj].end (), vk) == oneRing[vj].end ())
                    oneRing[vj].push_back (vk);
            }
        }
    }
}

// dalexiad (CERTH) additions
// --------------------------------------------------------------------------------------------------
void Mesh::clearTextureImages()
{
	for (unsigned int n=0;n<m_numOfImages;n++)
	{
		if (m_image[n])
		{
			delete [] m_image[n];
			m_image[n]=0;
		}

	}
	this->m_numOfImages=0;
	m_imNx=0; m_imNy=0;
}



void Mesh::setTextureImage(unsigned char* inputImage, unsigned int imNx, unsigned int imNy, unsigned int texImageID)
{
	setTextureImage(inputImage, imNx,  imNy, texImageID, true);
}


void Mesh::setTextureImage(unsigned char* inputImage, unsigned int imNx, unsigned int imNy, unsigned int texImageID, bool lock)
{
	if (texImageID>MAX_NUM_OF_TEXTURE_IMAGES-1)
		return; //Do nothing, just return

	if (m_numOfImages>0)//Already have an image
	{
		//Check whether the size is the same with the size of existing images
		if (imNx != m_imNx || imNy != m_imNy)
		{
			printf("Mesh::setTextureImage: Input image size differs from the size of existing texture images\n");
			return; //Do nothing, just return
		}
	}

	//Else, everything OK. Proceed normally
	if (lock)
		this->Lock();

	if (m_image[texImageID])
		delete m_image[texImageID];
	m_image[texImageID] = new unsigned char[3*imNx*imNy];	
	memcpy(m_image[texImageID],inputImage,3*imNx*imNy*sizeof(unsigned char));

	this->m_imNx = imNx;
	this->m_imNy = imNy;

	//Increase the number of images, if needed
	if (m_numOfImages<texImageID+1)
		m_numOfImages=texImageID+1;

	if (lock)
		this->UnLock();
}

unsigned char* Mesh::getTextureImage(unsigned int texImageID, unsigned int &imNx, unsigned int &imNy)
{
	if (texImageID<m_numOfImages && m_image[texImageID]!=0)
	{
		imNx = m_imNx;
		imNy = m_imNy;
		return m_image[texImageID];
	}

	//Else, something wrong happened
	imNx = 0;
	imNy = 0;
	return 0;	
}


void Mesh::SetRGBDepthCameraParams(unsigned int texID, const CRGBDepthCameraParams & params)
{

	SetRGBDepthCameraParams(texID,params,true);
}

void Mesh::SetRGBDepthCameraParams(unsigned int texID, const CRGBDepthCameraParams & params,bool lock)
{
	if(lock)
		Lock();
	if (texID>=MAX_NUM_OF_TEXTURE_IMAGES)
	{
		printf("SetRGBDepthCameraParams Error: texID>=MAX_NUM_OF_TEXTURE_IMAGES\n");
		return;
	}

	if (texID>=m_numOfImages)
		printf("SetRGBDepthCameraParams warning: texID>=m_numOfImages\n");




	this->m_RGBDepthCameraParams[texID] = params;

	if(lock)
		UnLock();
}

CRGBDepthCameraParams* Mesh::getRGBDepthCameraParams(unsigned int paramsID)
{
	return &(m_RGBDepthCameraParams[paramsID]);
}



void Mesh::GetUVTextureMappingCoords(unsigned int texID, unsigned int triangleID, float* u, float* v)
{
	if (texID>=MAX_NUM_OF_TEXTURE_IMAGES)
	{
		printf("GetUVTextureMappingCoords Error: texID>=MAX_NUM_OF_TEXTURE_IMAGES\n");
		u=0;
		v=0;
		return;
	}


	unsigned int* vertIndexes = _T+3*triangleID;
	float* XYZIn;
	float U1,V1;
	for (unsigned int vertCounter=0;vertCounter<3;vertCounter++)
	{
		//Get the x,y,z coord in the global coordinate system
		XYZIn = _V + 9*vertIndexes[vertCounter];

		//Ask for the  x,y pixels on the RGB image
		m_RGBDepthCameraParams[texID].FromGlobalCSToProjectiveRGB(XYZIn,U1,V1);

		u[vertCounter]=U1/this->m_imNx;
		v[vertCounter]=V1/this->m_imNy;
	}


}

void Nano3D::Mesh::copyImages( Mesh& m)
{
	copyImages(m,true);
	
}


void Nano3D::Mesh::copyImages( Mesh& m,bool lock )
{
	clearTextureImages();


	for(unsigned int i=0; i < m.m_numOfImages; i++) {
		unsigned char* pImage;
		unsigned int nX,nY;
		pImage = m.getTextureImage(i,nX,nY);
		setTextureImage(pImage,nX,nY,i,lock);
	}

	for(unsigned int i=0;i<m.m_numOfImages;i++) {
		SetRGBDepthCameraParams(i,*m.getRGBDepthCameraParams(i),lock);
	}
}

Mesh& Nano3D::Mesh::operator=( const Mesh & m )
{
	this->Lock();
	m.Lock();
	init (m, true, true); 

	copyImages(const_cast<Mesh&>(m),false); 
	memcpy(m_RotationTranslationModel,const_cast<Mesh&>(m).getRotationTranslationModel(),RTMODEL_LEN*sizeof(float));
	m_CaptureTimestamp = m.m_CaptureTimestamp;
	this->UnLock();
	m.UnLock();
	return (*this);
}



Mesh::Mesh() : m_CaptureTimestamp(0)
{
	init (0, NULL, 0, NULL, false, false);
	memset(m_RotationTranslationModel,0,RTMODEL_LEN*sizeof(float));
}

Mesh::Mesh( unsigned int numV, float * V ) : m_CaptureTimestamp(0)
{
	 init (numV, V, 0, NULL, false, false);
	 memset(m_RotationTranslationModel,0,RTMODEL_LEN*sizeof(float));
}

Mesh::Mesh (unsigned int numV, float * V, unsigned int numT, unsigned int * T) : m_CaptureTimestamp(0)
{
	init (numV, V, numT, T, false, false);
	memset(m_RotationTranslationModel,0,RTMODEL_LEN*sizeof(float));
}



Mesh::Mesh (const Mesh & m)
	: _V(NULL),
	_T(NULL),
	_numV(0),
	_numT(0),
	m_numOfImages(0)
{
	this->Lock();
	m.Lock();
	init (m, true, false); 
	copyImages(const_cast<Mesh&>(m),false); 
	m_CaptureTimestamp = m.m_CaptureTimestamp;
	this->UnLock();
	m.UnLock();
}





float* Mesh::getRotationTranslationModel()
{
	return m_RotationTranslationModel;
}

void Mesh::setRotationTranslationModel(const float* RTmodel)
{
	memcpy(m_RotationTranslationModel,RTmodel,RTMODEL_LEN*sizeof(float));
}


void Mesh::rotateMeshAroundY(float rotAngle )
{
	Lock();
	this->m_RotationTranslationModel[1]+=rotAngle;
	UnLock();

}


void Mesh::MoveMeshForwardBackward( float distance )
{
	Lock();

	float thetaY = m_RotationTranslationModel[1];
	float sinY, cosY;
	sinY=sin(3.14f/180*thetaY);
	cosY=cos(3.14f/180*thetaY);
	float dx= distance*sinY;
	float dz= distance*cosY;

	this->m_RotationTranslationModel[3]+=dx;
	this->m_RotationTranslationModel[5]+=dz;


	UnLock();
}



void Mesh::MoveMeshForCalibration(float dZ0 )
{
	Lock();

	this->m_RotationTranslationModel[6]+=dZ0;

	UnLock();
}


void Nano3D::Mesh::MoveMeshUpDown( float distance )
{
	Lock();

	this->m_RotationTranslationModel[4]+=distance;

	UnLock();
}

long long Nano3D::Mesh::getCaptureTimestamp() const
{
	return m_CaptureTimestamp;
}

void Nano3D::Mesh::setCaptureTimestamp( long long ts )
{
	m_CaptureTimestamp = ts;
}

// --------------------------------------------------------------------------------------------------