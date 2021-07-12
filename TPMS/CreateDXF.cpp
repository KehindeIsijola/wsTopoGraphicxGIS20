#include "stdafx.h"
#include <iostream>
#include <sstream> 
#include "dl_dxf.h"
#include "tpms.h"
#include "CreateDXF.h"
#include <fstream>
#include <iomanip>
#include <string>
//#include "..\TpSymbols.h"
// To avoid bug if the user will enter letters or words.

#pragma warning(disable : 4244) /* Ignore warnings for types macro redefinition */
#pragma warning(disable : 4305) /* Ignore warnings for types macro redefinition */
#pragma warning(disable : 4005) /* Ignore warnings for types macro redefinition */

using namespace std;
CStringArray mLayers;
CCreateDXF::CCreateDXF()
{
	m_RefPlanNo = _T("");
	m_Designation = _T("");
	m_PlanNo = _T("");
	m_SurName = _T("");
	m_TitleOfSurvey = _T("");
	m_Locality = _T("");
	m_LGA = _T("");
	m_Spr = _T("");
	m_DateOfSurvey = _T("");
	m_Scale = 500;
	m_dbTextSize = 1.20;
	m_beaconIdTextSize = 1.2;
	m_coordTextSize = 1.5;
	m_PlanNoTextSize = 1.5;
	m_SurNameTextSize = 1.5;
	m_DateTextSize = 1.5;
	m_TitleTextSize = 2.0;
	m_TitleBuddyTextSize = 1.5;
	m_PointStyle = 0.8;
	m_OrientTextSize = 1.2;
	m_ScaleTextSize = 1.0;
	m_AreaListingTextSize = 1.2;
	m_AreaTextSize = 1.2;
	m_OrPlanItemsTextSize = 1.2;
	m_BlockPlotTextSize = 1.0;
	m_BorderGap = 10.0;
	m_GridIntervalX = 100.0;
	m_GridIntervalY = 100.0;
	m_ShowArea = true;
	m_UpdateRegistry = false;
	mLayers.Add("0");
	mLayers.Add("Border");
	mLayers.Add("BearingsDistances");
	mLayers.Add("BoundaryLine");
	mLayers.Add("ConnectionLines");
	mLayers.Add("TitleText");
	mLayers.Add("SurveyorsSignature");
	mLayers.Add("PlanNumber");
	mLayers.Add("ExternalDetails");
	mLayers.Add("GridLines");
	mLayers.Add("BeaconID");
	mLayers.Add("Coordinates");
	mLayers.Add("Area");
	mLayers.Add("AreaListing");
	mLayers.Add("PlotIds");
	mLayers.Add("PointMarker");
	mLayers.Add("Orientation");
	mLayers.Add("ScaleText");
	mLayers.Add("ScaleGraphics");
	mLayers.Add("OtherItems");
	mLayers.Add("SurveyorsAddress");
//	mLayers.Add("YetToImplemented2");
//	mLayers.Add("YetToImplemented3");
//	mLayers.Add("YetToImplemented4");
//	mLayers.Add("YetToImplemented5");
//	mLayers.Add("YetToImplemented6");
//	mLayers.Add("YetToImplemented7");
//	mLayers.Add("YetToImplemented8");
//	mLayers.Add("YetToImplemented9");
}
CCreateDXF::~CCreateDXF()
{
}
void  CCreateDXF::DxfBegin(CString myDXFFile)
{
		
ofstream To_Dxf (myDXFFile, ios::out);

To_Dxf << 999		 << endl;
To_Dxf << "AutoCad Plot of TopoGraphicxGIS Output"	<< endl;
To_Dxf << 0		  << endl;
To_Dxf << "SECTION"  << endl;
To_Dxf <<    2		  << endl;
To_Dxf << "HEADER" << endl;
//To_Dxf <<    9		  << endl;
//To_Dxf << "$ACADVER"  << endl;
//To_Dxf <<	    1	  << endl;
//To_Dxf <<  "AC1015"     << endl;
To_Dxf <<    9		  << endl;
To_Dxf << "$ANGBASE"  << endl;
To_Dxf <<   50		  << endl;
To_Dxf << 90.0		  << endl;
To_Dxf <<    9		  << endl;
To_Dxf << "$ANGDIR"   << endl;
To_Dxf <<   70		  << endl;
To_Dxf <<	    1	  << endl;
To_Dxf <<    9		  << endl;
To_Dxf << "$AUNITS"   << endl;
To_Dxf <<   70		  << endl;
To_Dxf <<	    1	  << endl;
To_Dxf <<   9		  << endl;
To_Dxf << "$PDMODE"   << endl;
To_Dxf <<  70		  << endl;
To_Dxf <<    	64	  << endl;
To_Dxf <<   9		  << endl;
To_Dxf << "$PDSIZE"   << endl;
To_Dxf <<  40		  << endl;
To_Dxf << 5.0		  << endl;
To_Dxf <<    9		  << endl;
To_Dxf << "$AUPREC"   << endl;
To_Dxf <<   70		  << endl;
To_Dxf <<	    6	  << endl;
To_Dxf <<    9		  << endl;
To_Dxf << "$DIMAUNIT"  << endl;
To_Dxf <<   70		  << endl;
To_Dxf <<	    1     << endl;
To_Dxf << 0		      << endl;
To_Dxf << "ENDSEC"   << endl;

To_Dxf << 0		  << endl;
To_Dxf << "SECTION"  << endl;
To_Dxf << 2		  << endl;
To_Dxf << "ENTITIES" << endl;
To_Dxf.close();
}
void  CCreateDXF::DxfBegin(DL_WriterA* dw, DL_Dxf* dxf)
{
	
            dxf->writeHeader(*dw);
            dw->dxfString(9, "$ANGBASE");
            dw->dxfReal(50, 90.0);
            dw->dxfString(9, "$ANGDIR");
            dw->dxfInt(70, 1);
            dw->dxfString(9, "$AUNITS");
            dw->dxfInt(70, 1);
            dw->dxfString(9, "$PDMODE");
            dw->dxfInt(70, 64);
            dw->dxfString(9, "$PDSIZE");
            dw->dxfReal(40, 5.0);
            dw->dxfString(9, "$AUPREC");
            dw->dxfInt(70, 6);
            dw->dxfString(9, "$DIMAUNIT");
            dw->dxfInt(70, 1);
            dw->sectionEnd();

            dw->sectionTables();
            dxf->writeVPort(*dw);
            dw->tableLinetypes(3);
            dxf->writeLinetype(*dw, DL_LinetypeData("BYBLOCK", "BYBLOCK", 0, 0, 0.0));
            dxf->writeLinetype(*dw, DL_LinetypeData("BYLAYER", "BYLAYER", 0, 0, 0.0));
            dxf->writeLinetype(*dw, DL_LinetypeData("CONTINUOUS", "Continuous", 0, 0, 0.0));
                    dw->tableEnd();
            int numberOfLayers = 20;
            dw->tableLayers(numberOfLayers);

 //           for(int i = 0; i < mLayers.GetCount(); i++)
 //               {
            dxf->writeLayer(*dw,
                           DL_LayerData("0", 0),
                           DL_Attributes(
                               std::string(""),      // leave empty
                               DL_Codes::black,        // default color
                               100,                  // default width
                               "CONTINUOUS", 1.0));       // default line style
 //               }

            dxf->writeLayer(*dw,
                           DL_LayerData("Border", 0),
                           DL_Attributes(
                               std::string(""),
                               DL_Codes::black,
                               100,
                               "CONTINUOUS", 1.0));

            dxf->writeLayer(*dw,
                           DL_LayerData("BearingsDistances", 0),
                           DL_Attributes(
                               std::string(""),
                               DL_Codes::black,
                               100,
                               "CONTINUOUS", 1.0));
            dxf->writeLayer(*dw,
                           DL_LayerData("BoundaryLine", 0),
                           DL_Attributes(
                               std::string(""),
                               DL_Codes::black,
                               100,
                               "CONTINUOUS", 1.0));
            dxf->writeLayer(*dw,
                           DL_LayerData("ConnectionLines", 0),
                           DL_Attributes(
                               std::string(""),
                               DL_Codes::blue,
                               100,
                               "CONTINUOUS", 1.0));
            dxf->writeLayer(*dw,
                           DL_LayerData("TitleText", 0),
                           DL_Attributes(
                               std::string(""),
                               DL_Codes::black,
                               100,
                               "CONTINUOUS", 1.0));
            dxf->writeLayer(*dw,
                           DL_LayerData("SurveyorsSignature", 0),
                           DL_Attributes(
                               std::string(""),
                               DL_Codes::black,
                               100,
                               "CONTINUOUS", 1.0));
            dxf->writeLayer(*dw,
                           DL_LayerData("PlanNumber", 0),
                           DL_Attributes(
                               std::string(""),
                               DL_Codes::black,
                               100,
                               "CONTINUOUS", 1.0));
            dxf->writeLayer(*dw,
                           DL_LayerData("ExternalDetails", 0),
                           DL_Attributes(
                               std::string(""),
                               DL_Codes::black,
                               100,
                               "CONTINUOUS", 1.0));
            dxf->writeLayer(*dw,
                           DL_LayerData("GridLines", 0),
                           DL_Attributes(
                               std::string(""),
                               DL_Codes::green,
                               100,
                               "CONTINUOUS", 1.0));
            dxf->writeLayer(*dw,
                           DL_LayerData("BeaconID", 0),
                           DL_Attributes(
                               std::string(""),
                               DL_Codes::black,
                               100,
                               "CONTINUOUS", 1.0));
            dxf->writeLayer(*dw,
                           DL_LayerData("Coordinates", 0),
                           DL_Attributes(
                               std::string(""),
                               DL_Codes::black,
                               100,
                               "CONTINUOUS", 1.0));
            dxf->writeLayer(*dw,
                           DL_LayerData("Area", 0),
                           DL_Attributes(
                               std::string(""),
                               DL_Codes::black,
                               100,
                               "CONTINUOUS", 1.0));
            dxf->writeLayer(*dw,
                           DL_LayerData("AreaListing", 0),
                           DL_Attributes(
                               std::string(""),
                               DL_Codes::black,
                               100,
                               "CONTINUOUS", 1.0));
            dxf->writeLayer(*dw,
                           DL_LayerData("PlotIds", 0),
                           DL_Attributes(
                               std::string(""),
                               DL_Codes::black,
                               100,
                               "CONTINUOUS", 1.0));
            dxf->writeLayer(*dw,
                           DL_LayerData("PointMarker", 0),
                           DL_Attributes(
                               std::string(""),
                               DL_Codes::black,
                               100,
                               "CONTINUOUS", 1.0));
            dxf->writeLayer(*dw,
                           DL_LayerData("Orientation", 0),
                           DL_Attributes(
                               std::string(""),
                               DL_Codes::black,
                               100,
                               "CONTINUOUS", 1.0));
            dxf->writeLayer(*dw,
                           DL_LayerData("ScaleText", 0),
                           DL_Attributes(
                               std::string(""),
                               DL_Codes::black,
                               100,
                               "CONTINUOUS", 1.0));
            dxf->writeLayer(*dw,
                           DL_LayerData("ScaleGraphics", 0),
                           DL_Attributes(
                               std::string(""),
                               DL_Codes::black,
                               100,
                               "CONTINUOUS", 1.0));
            dxf->writeLayer(*dw,
                           DL_LayerData("OtherItems", 0),
                           DL_Attributes(
                               std::string(""),
                               DL_Codes::black,
                               100,
                               "CONTINUOUS", 1.0));

                                       dw->tableEnd();

            dw->tableStyle(1);
            dxf->writeStyle(*dw, DL_StyleData("standard", 0, 2.5, 1.0, 0.0, 0, 2.5, "txt", ""));
            dw->tableEnd();

            dxf->writeView(*dw);
            dxf->writeUcs(*dw);

            dw->tableAppid(1);
            dxf->writeAppid(*dw, "ACAD");
            dw->tableEnd();

            dxf->writeDimStyle(*dw, 1, 1, 1, 1, 1);

            dxf->writeBlockRecord(*dw);
            dxf->writeBlockRecord(*dw, "myblock1");
            dxf->writeBlockRecord(*dw, "myblock2");
            dw->tableEnd();

            dw->sectionEnd();

            dw->sectionBlocks();
            dxf->writeBlock(*dw, DL_BlockData("*Model_Space", 0, 0.0, 0.0, 0.0));
            dxf->writeEndBlock(*dw, "*Model_Space");
            dxf->writeBlock(*dw, DL_BlockData("*Paper_Space", 0, 0.0, 0.0, 0.0));
            dxf->writeEndBlock(*dw, "*Paper_Space");
            dxf->writeBlock(*dw, DL_BlockData("*Paper_Space0", 0, 0.0, 0.0, 0.0));
            dxf->writeEndBlock(*dw, "*Paper_Space0");

    dxf->writeBlock(*dw, DL_BlockData("myblock1", 0, 0.0, 0.0, 0.0));
    // ...
    // write block entities e.g. with dxf->writeLine(), ..
    // ...
    dxf->writeEndBlock(*dw, "myblock1");

    dxf->writeBlock(*dw, DL_BlockData("myblock2", 0, 0.0, 0.0, 0.0));
    // ...
    // write block entities e.g. with dxf->writeLine(), ..
    // ...
    dxf->writeEndBlock(*dw, "myblock2");
            dw->sectionEnd();
            dw->sectionEntities();
}
void  CCreateDXF::DxfEnd (DL_WriterA* dw, DL_Dxf* dxf)
{
    dw->sectionEnd();

    dxf->writeObjects(*dw);
    dxf->writeObjectsEnd(*dw);

    dw->dxfEOF();
    dw->close();
}
void  CCreateDXF::DxfEnd (CString myDXFFile)
{
// Creation of an output stream objet in text mode.
// end of sequence objects of dxf file.
	
ofstream To_Dxf (myDXFFile, ios::app);
To_Dxf << 0		  << endl;
To_Dxf << "ENDSEC"   << endl;
To_Dxf << 0		  << endl;
To_Dxf << "EOF";
To_Dxf.close();
}
void CCreateDXF::Point ( float x, float y, CString myDXFFile, int iColor, LAYERTYPES layer)
{
	
// Creation of an output stream objet in text mode.
	ofstream To_Dxf (myDXFFile, ios::app);
	To_Dxf  << 0		  << endl;
	To_Dxf  << "POINT"   << endl;
	To_Dxf  << 8		  << endl;	
	To_Dxf  << mLayers[(int)layer]    << endl;
	To_Dxf  << 62		<< endl;
	To_Dxf  <<  iColor		<< endl;
	To_Dxf  << 10		 << endl;	// XYZ 
	To_Dxf  <<  setiosflags( ios::fixed ) << setprecision( 4 ) << x	<< endl;	
// X in UCS (User Coordinate System)coordinates
	To_Dxf  << 20		 << endl;
	To_Dxf  << setiosflags( ios::fixed ) << setprecision( 4 ) << y	<< endl;	
// Y in UCS (User Coordinate System)coordinates
	To_Dxf  << 30		 << endl;
	To_Dxf  << 0.0		<< endl;	
	To_Dxf.close();
}
void CCreateDXF::Point ( float x, float y, DL_WriterA* dw, DL_Dxf* dxf, int iColor, LAYERTYPES layer)
{
	
    // write all entities in model space:
    dxf->writePoint(
        *dw,
        DL_PointData(x, y, 0.0), DL_Attributes((char*)mLayers[(int)layer].GetBuffer(), 256, -1, "BYLAYER", 1.0));
}
void CCreateDXF::Line ( float x1, float y1, float x2, float y2, CString myDXFFile, int iColor, LAYERTYPES layer)
{
// Creation of an output stream objet in text mode.
	ofstream To_Dxf (myDXFFile, ios::app);
// Draw the line
	To_Dxf  << 0		  << endl;
	To_Dxf  << "LINE"   << endl;
//	To_Dxf <<  5		<< endl;
//	To_Dxf << 330		<< endl;
//	To_Dxf << "1F"		<< endl;
//	To_Dxf << 100		<< endl;
//	To_Dxf << "AcDbEntity"	<< endl;
	To_Dxf  << 8		  << endl;	
	To_Dxf  <<  mLayers[(int)layer]    << endl;
	To_Dxf  << 62		<< endl;
	To_Dxf  << iColor	<< endl;
//	To_Dxf  << 100		  << endl;
//	To_Dxf  << "AcDbLine"     << endl;
	To_Dxf  << 10		 << endl;	
	To_Dxf  << setiosflags( ios::fixed ) << setprecision( 4 ) << x1	<< endl;	
// X in UCS (User Coordinate System)coordinates
	To_Dxf  << 20		 << endl;
	To_Dxf <<  setiosflags( ios::fixed ) << setprecision( 4 ) << y1	<< endl;	
// Y in UCS (User Coordinate System)coordinates
	To_Dxf  << 30		 << endl;
	To_Dxf  << 0.0		<< endl;	
	To_Dxf  << 11		 << endl;
	To_Dxf  << setiosflags( ios::fixed ) << setprecision( 4 ) << x2	<< endl;	
// X in UCS (User Coordinate System)coordinates
	To_Dxf  << 21		 << endl;
	To_Dxf  << setiosflags( ios::fixed ) << setprecision( 4 )  << y2	<< endl;	
// Y in UCS (User Coordinate System)coordinates
	To_Dxf  << 31		 << endl;
	To_Dxf  << 0.0		<< endl;	
	To_Dxf.close();
}
void CCreateDXF::Line ( float x1, float y1, float x2, float y2, DL_WriterA* dw, DL_Dxf* dxf, int iColor, LAYERTYPES layer)
{
    dxf->writeLine(
        *dw,
        DL_LineData(x1,   // start point
                    y1,
                    0.0,
                    x2,   // end point
                    y2,
                    0.0),
                    DL_Attributes((char*)mLayers[(int)layer].GetBuffer(), 256, -1, "BYLAYER", 1.0));
}
void CCreateDXF::Circle (float radius, float x, float y, CString myDXFFile, int iColor, LAYERTYPES layer)
{
	// Propeties of a circle not bound in any AutoCAd version
	
//In AutoCAD 2000 we can have more less 4000 lines of code here. 
	
	ofstream To_Dxf (myDXFFile, ios::app);
// Draw the circle
	To_Dxf  << 0			  << endl;
	To_Dxf  << "CIRCLE"   << endl;
	To_Dxf  << 8		  << endl;	
	To_Dxf  <<  mLayers[(int)layer]    << endl;
	To_Dxf  << 62			<< endl;
	To_Dxf  << iColor		<< endl;
	To_Dxf  << 10		 << endl;	// XYZ is the Center point of circle
	To_Dxf  <<  setiosflags( ios::fixed ) << setprecision( 4 ) << x		<< endl;	
// X in UCS (User Coordinate System)coordinates
	To_Dxf  << 20		 << endl;
	To_Dxf  << setiosflags( ios::fixed ) << setprecision( 4 ) << y		<< endl;	
// Y in UCS (User Coordinate System)coordinates
	To_Dxf  << 30		 << endl;
	To_Dxf  << 0.0		<< endl;	
// Z in UCS (User Coordinate System)coordinates
	To_Dxf  << 40		 << endl;	
	To_Dxf  << setiosflags( ios::fixed ) << setprecision( 4 ) << radius	  << endl;	
// radius of circle
 To_Dxf.close();
}
void CCreateDXF::Circle (float radius, float x, float y, DL_WriterA* dw, DL_Dxf* dxf, int iColor, LAYERTYPES layer)
{
dxf->writeCircle(*dw, DL_CircleData(x, y, 0.0, radius), 
                 DL_Attributes((char*)mLayers[(int)layer].GetBuffer(), 256, -1, "BYLAYER", 1.0));
    }
void CCreateDXF::Text ( float x, float y, float th, float rot, char* text, CString myDXFFile, int iColor, LAYERTYPES layer)
{
		
// Creation of an output stream objet in text mode.
	ofstream To_Dxf (myDXFFile, ios::app);
// Draw the text
	To_Dxf  << 0		  << endl;
	To_Dxf  << "TEXT"     << endl;
	To_Dxf  << 8		  << endl;	
	To_Dxf  << mLayers[(int)layer]    << endl;
	To_Dxf  << 62		   << endl;
	To_Dxf  << iColor		<< endl;
	To_Dxf  << 10	      << endl;
	To_Dxf  << setiosflags( ios::fixed ) << setprecision( 4 ) << x		<< endl;	
// X in UCS (User Coordinate System)coordinates
	To_Dxf  << 20		 << endl;
	To_Dxf  << setiosflags( ios::fixed ) << setprecision( 4 ) << y		<< endl;	
// Y in UCS (User Coordinate System)coordinates
	To_Dxf  << 30		 << endl;
	To_Dxf  << 0.0		 << endl;	
	To_Dxf  << 40		 << endl;
	To_Dxf  << th		 << endl;
// text heigth
	To_Dxf  << 1		 << endl;
	To_Dxf  << text		 << endl;
// the string to write
	To_Dxf  << 50		 << endl;
	To_Dxf  << rot		<< endl;
// text rotation in decimal degrees
	To_Dxf.close();
}
void CCreateDXF::Text ( float x, float y, float th, float rot, char* text, DL_WriterA* dw, DL_Dxf* dxf, int iColor, LAYERTYPES layer)
{
      dxf->writeText(*dw, DL_TextData(x, y, 0.0, 0.0, 0.0, 1.0, th, 1, 0, 5, 2,text, "standard", rot),
               DL_Attributes((char*)mLayers[(int)layer].GetBuffer(), 256, -1, "BYLAYER", 1.0));
 
    }
 int CCreateDXF::DXFGridLines( float x1, float y1, float x2, float y2, CString myDXFFile, int iColor, LAYERTYPES layer)
{

	int nSpacesX = (x2 - x1)/m_GridIntervalX + 0.5;
	int nSpacesY = (y2 - y1)/m_GridIntervalY + 0.5;
    float y3 = y1 + m_GridIntervalY * nSpacesY;
    float x3 = x1 + m_GridIntervalX * nSpacesX;
    x3 = x3 > x2? x2 : x3;
    y3 = y3 > y2? y2 : y3;

	Line(x1, y1, x1, y3, myDXFFile, iColor,  layer);
	Line(x1, y3, x3, y3, myDXFFile, iColor,  layer);
	Line(x3, y3, x3, y1, myDXFFile, iColor,  layer);
	Line(x1, y1, x3, y1, myDXFFile, iColor,  layer);
    float x31, y31;
			
	for (int i = 1; i <= nSpacesY; i++)
	{
		double nn = double(i);
		y31 = y1 + (m_GridIntervalY * nn);
        y31 = y31 > y2? y2 : y31;
		Line(x1, y31, x3, y31, myDXFFile, iColor, layer);
	}

	for (int i = 1; i <= nSpacesX; i++)
	{
		double nn = double(i);
		x31 = x1 + (m_GridIntervalX * nn);
        x31 =x31 > x2? x2 : x31;
		Line(x31, y1, x31, y3, myDXFFile, iColor, layer);
	}

	double size = 2.5;
	CString Title5;
			int dot;
	for (int i = 0; i <= nSpacesY; i++)
	{
		double nn = double(i);
		y31 = y1 + (m_GridIntervalY * nn);
        y31 = y31 > y2? y2 : y31;
		Title5 = d2s(y31); 
		dot = Title5.Find('.');
		Title5 = Title5.Left(dot);
		Text(x1-20.0, y31, size, 0.0, (char*)Title5.GetBuffer(),  myDXFFile, iColor, layer);
		Text(x3, y31, size, 0.0, (char*)Title5.GetBuffer(),  myDXFFile, iColor, layer);
	}

	for (int i = 0; i <= nSpacesX; i++)
	{
		double nn = double(i);
		x31 = x1 + (m_GridIntervalX * nn);
        x31 =x31 > x2? x2 : x31;
		Title5 = d2s(x31);
		dot = Title5.Find('.');
		Title5 = Title5.Left(dot);
		Text(x31, y3-1.0, size, -90.0, (char*)Title5.GetBuffer(),  myDXFFile, iColor, layer);
		Text(x31, y1+1.0, size, 90.0, (char*)Title5.GetBuffer(),  myDXFFile, iColor, layer);
	}
	Title5.ReleaseBuffer();
	return 5;
}
int CCreateDXF::DXFGridLines( float x1, float y1, float x2, float y2, DL_WriterA* dw, DL_Dxf* dxf, int iColor, LAYERTYPES layer)
{

	int nSpacesX = (x2 - x1)/m_GridIntervalX + 0.5;
	int nSpacesY = (y2 - y1)/m_GridIntervalY + 0.5;
    float y3 = y1 + m_GridIntervalY * nSpacesY;
    float x3 = x1 + m_GridIntervalX * nSpacesX;
    x3 = x3 > x2? x2 : x3;
    y3 = y3 > y2? y2 : y3;

	Line(x1, y1, x1, y3, dw, dxf, iColor,  layer);
	Line(x1, y3, x3, y3, dw, dxf, iColor,  layer);
	Line(x3, y3, x3, y1, dw, dxf, iColor,  layer);
	Line(x1, y1, x3, y1, dw, dxf, iColor,  layer);
    float x31, y31;
			
	for (int i = 1; i <= nSpacesY; i++)
	{
		double nn = double(i);
		y31 = y1 + (m_GridIntervalY * nn);
        y31 = y31 > y2? y2 : y31;
		Line(x1, y31, x3, y31, dw, dxf, iColor, layer);
	}

	for (int i = 1; i <= nSpacesX; i++)
	{
		double nn = double(i);
		x31 = x1 + (m_GridIntervalX * nn);
        x31 =x31 > x2? x2 : x31;
		Line(x31, y1, x31, y3, dw, dxf, iColor, layer);
	}

	double size = 2.5;
	CString Title5;
			int dot;
	for (int i = 0; i <= nSpacesY; i++)
	{
		double nn = double(i);
		y31 = y1 + (m_GridIntervalY * nn);
        y31 = y31 > y2? y2 : y31;
		Title5 = d2s(y31); 
		dot = Title5.Find('.');
		Title5 = Title5.Left(dot);
		Text(x1-20.0, y31, size, 0.0, (char*)Title5.GetBuffer(),  dw, dxf, iColor, layer);
		Text(x3, y31, size, 0.0, (char*)Title5.GetBuffer(),  dw, dxf, iColor, layer);
	}

	for (int i = 0; i <= nSpacesX; i++)
	{
		double nn = double(i);
		x31 = x1 + (m_GridIntervalX * nn);
        x31 =x31 > x2? x2 : x31;
		Title5 = d2s(x31);
		dot = Title5.Find('.');
		Title5 = Title5.Left(dot);
		Text(x31, y3-1.0, size, -90.0, (char*)Title5.GetBuffer(),  dw, dxf, iColor, layer);
		Text(x31, y1+1.0, size, 90.0, (char*)Title5.GetBuffer(),  dw, dxf, iColor, layer);
	}
	Title5.ReleaseBuffer();
	return 5;
}
int CCreateDXF::DXFBorder( float x1, float y1, float x2, float y2, CString myDXFFile, int iColor, LAYERTYPES layer)
{

	Line(x1, y1, x1, y2, myDXFFile, iColor, layer);
	Line(x1, y2, x2, y2, myDXFFile,iColor,  layer);
	Line(x2, y2, x2, y1, myDXFFile, iColor, layer);
	Line(x1, y1, x2, y1, myDXFFile, iColor, layer);

	CString Title1 = _T("AutoCad Plotting Of TogoGraphicxGIS Output ");
	double size = 2.0;
	Text(x1, y2+25, size, 0.0, (char*)Title1.GetBuffer(),  myDXFFile, iColor, layer);
	CString Title2 = _T("CopyRight: Kehinde O. A. Isijola, 2015");
	double yDelta = y1 - 30;
	Text(x1, y2+20, size, 0.0, (char*)Title2.GetBuffer(),  myDXFFile,iColor, layer);
	CString datePatt = _T("d/M/yyyy hh:mm:ss tt  UTC");
	CTime currentTime = CTime::GetCurrentTime(); 
	CString Title3;
	Date2Str(currentTime, Title3);
	Text(x1, y2+15, size, 0.0, (char*)Title3.GetBuffer(),  myDXFFile, iColor, layer);
	CString Title4 = _T("Eastings");
	size = 4.0;
	Text(x1+6, y2-6.0, size, 0.0, (char*)Title4.GetBuffer(),  myDXFFile, iColor, layer);
	CString Title7 = _T(" Northings");
	Text(x1+2, y2-3.0, size, -90.0, (char*)Title7.GetBuffer(),  myDXFFile, iColor, layer);
	return 5;
}
int CCreateDXF::DXFBorder( float x1, float y1, float x2, float y2, DL_WriterA* dw, DL_Dxf* dxf, int iColor, LAYERTYPES layer)
{

	Line(x1, y1, x1, y2, dw, dxf, iColor, layer);
	Line(x1, y2, x2, y2, dw, dxf,iColor,  layer);
	Line(x2, y2, x2, y1, dw, dxf, iColor, layer);
	Line(x1, y1, x2, y1, dw, dxf, iColor, layer);

	CString Title1 = _T("AutoCad Plotting Of TogoGraphicxGIS Output ");
	double size = 2.0;
	Text(x1, y2+25, size, 0.0, (char*)Title1.GetBuffer(),   dw, dxf, iColor, layer);
	CString Title2 = _T("CopyRight: Kehinde O. A. Isijola, 2015");
	double yDelta = y1 - 30;
	Text(x1, y2+20, size, 0.0, (char*)Title2.GetBuffer(),   dw, dxf,iColor, layer);
	CString datePatt = _T("d/M/yyyy hh:mm:ss tt  UTC");
	CTime currentTime = CTime::GetCurrentTime(); 
	CString Title3;
	Date2Str(currentTime, Title3);
	Text(x1, y2+15, size, 0.0, (char*)Title3.GetBuffer(),   dw, dxf, iColor, layer);
	CString Title4 = _T("Eastings");
	size = 4.0;
	Text(x1+6, y2-6.0, size, 0.0, (char*)Title4.GetBuffer(),   dw, dxf, iColor, layer);
	CString Title7 = _T(" Northings");
	Text(x1+2, y2-3.0, size, -90.0, (char*)Title7.GetBuffer(),   dw, dxf, iColor, layer);
	return 5;
}
void CCreateDXF::MText ( float x, float y, float th, float rot, char* text, DL_WriterA* dw, DL_Dxf* dxf, int iColor, LAYERTYPES layer)
{
		
    dxf->writeMText(*dw, DL_MTextData(x, y, 0.0, 0.0, 0.0, 1.0,th,3.0,5,1,1,0.25,text,"standard",rot),
                        DL_Attributes("BearingsDistances",256, -1, "BYLAYER", 1.0));
}
void CCreateDXF::MText ( float x, float y, float th, float rot, char* text, CString myDXFFile, int iColor, LAYERTYPES layer)
{
// Creation of an output stream objet in text mode.
	ofstream To_Dxf (myDXFFile, ios::app);
// Draw the text
	To_Dxf  << 0		  << endl;
	To_Dxf  << "MTEXT"     << endl;
	To_Dxf  << 100		  << endl;
	To_Dxf  << "AcDbEntity"     << endl;
	To_Dxf  << 8		  << endl;	
	To_Dxf  << mLayers[(int)layer]    << endl;
	To_Dxf  << 62		   << endl;
	To_Dxf  << iColor		<< endl;
	To_Dxf  << 100		  << endl;
	To_Dxf  << "AcDbMText"     << endl;
	To_Dxf  << 10	      << endl;
	To_Dxf  << setiosflags( ios::fixed ) << setprecision( 4 ) << x		<< endl;	
// X in UCS (User Coordinate System)coordinates
	To_Dxf  << 20		 << endl;
	To_Dxf  << setiosflags( ios::fixed ) << setprecision( 4 ) << y		<< endl;	
// Y in UCS (User Coordinate System)coordinates
	To_Dxf  << 30		 << endl;
	To_Dxf  << 0.0		 << endl;	
// text heigth
	To_Dxf  << 40		 << endl;
	To_Dxf  << th		 << endl;
// reference rectangle width
	To_Dxf  << 41		 << endl;
	To_Dxf  << 2.705	 << endl;
// attachment point
	To_Dxf  << 71		 << endl;
	To_Dxf  << 1	 << endl;// top left
// the string to write
	To_Dxf  << 1		 << endl;
	To_Dxf  << text		 << endl;
	To_Dxf  << 50		 << endl;
	To_Dxf  << rot		<< endl;
// text rotation in decimal degrees
	To_Dxf.close();
		
}
 


