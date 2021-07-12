#pragma once
#include "dl_dxf.h"

using namespace System;
using namespace System::IO;
using namespace System::Windows::Forms;
using namespace System::Collections;
using namespace System::Data;
using namespace System::Collections::Generic;

ref class CCreateDxfFile
{
public:
	CCreateDxfFile();
	~CCreateDxfFile();
	private:
		void DxfBegin(DL_Dxf dxf, String^ dxfFile);
		void DxfEnd(DL_Dxf dxf, String^ dxfFile, DL_Codes::version);
		void DrawPoint(double x, double y, DL_Dxf dxf, String^ dxfFile, DL_Codes::color iColor, DL_Attributes layerA);
		void DrawLine(double x1, double y1, double x2, double y2, DL_Dxf dxf, String^ dxfFile, DL_Codes::color iColor, DL_Attributes layerA);
		void DrawDimensionbd(String^ text, double x1, double y1, double x2, double y2, double th, DL_Dxf dxf, String^ dxfFile, DL_Codes::color iColor, DL_Attributes layerA);


};

