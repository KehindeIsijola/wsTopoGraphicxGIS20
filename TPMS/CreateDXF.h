#pragma once


#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS __declspec(dllimport)
#endif
#include "dl_writer_ascii.h"
#include "dl_dxf.h"

class  CLASS_DECL_TPMS  CCreateDXF 
{
public:
	CCreateDXF();
	~CCreateDXF();

	void DxfBegin(CString myDXFFile);
	void DxfEnd(CString myDXFFile);
	void DxfBegin(DL_WriterA* dw, DL_Dxf* dxf);
	void DxfEnd(DL_WriterA* dw, DL_Dxf* dxf);

	static  CString m_RefPlanNo;
	static CString m_SurveyorsAddress;
	static  CString m_Designation;
	static	CString m_PlanNo;
	static  CString m_SurName;
	static  CString m_TitleOfSurvey;
	static  CString m_DistanceUnit;
	static  CString m_Locality;
	static  CString m_LGA;
	static  CString m_Spr;
	static  CString m_DateOfSurvey;
	static  CString m_ScaleText;
	static  int m_Scale;
	static  float m_dbTextSize;
	static  float m_beaconIdTextSize;
	static 	float m_coordTextSize;
	static 	float m_PlanNoTextSize;
	static 	float m_SurNameTextSize;
	static 	float m_DateTextSize;
	static 	float m_TitleTextSize;
	static 	float m_TitleBuddyTextSize;
	static 	float m_PointStyle;
	static 	float m_OrientTextSize;
	static 	float m_ScaleTextSize;
	static 	float m_AreaTextSize;
	static 	float m_AreaListingTextSize;
	static 	float m_BlockPlotTextSize;
	static 	float m_OrPlanItemsTextSize;
	static  float m_BorderGap;
	static  float m_GridIntervalX;
	static  float m_GridIntervalY;
	static  bool m_ShowArea;
	static  bool m_UpdateRegistry;
	// write dxf code for circle into myDXFFile with
// radius r, centered at x, y
// at specified layer and colour
	void Circle(float radius, float x, float y, CString myDXFFile, int iColor = 44, LAYERTYPES layer = LAYERTYPES::layer_none);
    void Circle(float radius, float x, float y, DL_WriterA* dw, DL_Dxf* dxf, int iColor = 44, LAYERTYPES layer = LAYERTYPES::layer_none);
	void Point(float x,float y, CString myDXFFile, int iColor = 44, LAYERTYPES layer = layer_beaconId);
	void Point(float x,float y, DL_WriterA* dw, DL_Dxf* dxf, int iColor, LAYERTYPES layer = layer_beaconId);
	void Line ( float x1, float y1, float x2, float y2, CString myDXFFile, int iColor = 44, LAYERTYPES layer = layer_none);
	void Line ( float x1, float y1, float x2, float y2, DL_WriterA* dw, DL_Dxf* dxf, int iColor = 44, LAYERTYPES layer = layer_none);
	void Text( float x, float y, float th, float rot, char* text, CString myDXFFile, int iColor = 44, LAYERTYPES layer = layer_Scaletext);
	void Text( float x, float y, float th, float rot, char* text, DL_WriterA* dw, DL_Dxf* dxf, int iColor = 44, LAYERTYPES layer = layer_Scaletext);
	void MText( float x, float y, float th, float rot, char* text, CString myDXFFile, int iColor = 44, LAYERTYPES layer = layer_Scaletext);
	void MText( float x, float y, float th, float rot, char* text, DL_WriterA* dw, DL_Dxf* dxf, int iColor = 44, LAYERTYPES layer = layer_Scaletext);
	int DXFBorder( float x1, float y1, float x2, float y2, CString myDXFFile, int iColor = 44, LAYERTYPES layer = layer_border);
	int DXFBorder( float x1, float y1, float x2, float y2, DL_WriterA* dw, DL_Dxf* dxf, int iColor = 44, LAYERTYPES layer = layer_border);
	int DXFGridLines( float x1, float y1, float x2, float y2, CString myDXFFile, int iColor = 44, LAYERTYPES layer = layer_grid_lines);
	int DXFGridLines( float x1, float y1, float x2, float y2, DL_WriterA* dw, DL_Dxf* dxf, int iColor = 44, LAYERTYPES layer = layer_grid_lines);

};


