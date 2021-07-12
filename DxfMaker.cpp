#include "stdafx.h"
#include "DxfMaker.h"

CDxfMaker::CDxfMaker()
{
}
CDxfMaker::~CDxfMaker()
{
}
// <param name="ACPL">list of initial values</param>
/// <summary>
/// 
/// <param name="dataIable">datatable instance</param>
/// <param name="iStartRow">start row of datatable</param>
/// <param name="iEndRow">end row of datatable</param>
/// <param name="ah">autoCad header structure instance initializer</param>
/// <param name="objectList">list of initial values</param>
/// </summary>
	void CDxfMaker::DxfBegin(DL_Dxf dxf)
	{

		DL_WriterA* dw = dxf.out("dimension.dxf", DL_Codes::AC1015);




	}

int CDxfMaker::CreateDxfFile()
{



    DL_WriterA* dw = dxf.out("dimension.dxf", DL_Codes::AC1015);
 
    // section header:
    dxf.writeHeader(*dw);
    dw->sectionEnd();
 
    // section tables:
    dw->sectionTables();

    // VPORT:
    dxf.writeVPort(*dw);

    // LTYPE:
    dw->tableLinetypes(1);
    dxf.writeLinetype(*dw, DL_LinetypeData("CONTINUOUS", "Continuous", 0, 0, 0.0));
    dxf.writeLinetype(*dw, DL_LinetypeData("BYLAYER", "", 0, 0, 0.0));
    dxf.writeLinetype(*dw, DL_LinetypeData("BYBLOCK", "", 0, 0, 0.0));
    dw->tableEnd();

    // LAYER:
    dw->tableLayers(1);
    dxf.writeLayer(
        *dw,
        DL_LayerData("0", 0),
        DL_Attributes("", 1, 0x00ff0000, 15, "CONTINUOUS")
    );
    dw->tableEnd();

    // STYLE:
    dw->tableStyle(1);
    DL_StyleData style("Standard", 0, 0.0, 1.0, 0.0, 0, 2.5, "txt", "");
    style.bold = false;
    style.italic = false;
    dxf.writeStyle(*dw, style);
    dw->tableEnd();

    // VIEW:
    dxf.writeView(*dw);

    // UCS:
    dxf.writeUcs(*dw);

    // APPID:
    dw->tableAppid(1);
    dxf.writeAppid(*dw, "ACAD");
    dw->tableEnd();

    // DIMSTYLE:
    dxf.writeDimStyle(*dw, 2.5, 0.625, 0.625, 0.625, 2.5);

    // BLOCK_RECORD:
    dxf.writeBlockRecord(*dw);
    dw->tableEnd();

    dw->sectionEnd();
 
    // BLOCK:
    dw->sectionBlocks();
    dxf.writeBlock(*dw, DL_BlockData("*Model_Space", 0, 0.0, 0.0, 0.0));
    dxf.writeEndBlock(*dw, "*Model_Space");
    dxf.writeBlock(*dw, DL_BlockData("*Paper_Space", 0, 0.0, 0.0, 0.0));
    dxf.writeEndBlock(*dw, "*Paper_Space");
    dxf.writeBlock(*dw, DL_BlockData("*Paper_Space0", 0, 0.0, 0.0, 0.0));
    dxf.writeEndBlock(*dw, "*Paper_Space0");
    dw->sectionEnd();
 
    // ENTITIES:
    dw->sectionEntities();
 
    DL_Attributes attributes("0", 256, -1, -1, "BYLAYER");

    // LINE:
    DL_LineData lineData(10, 5, 0, 30, 5, 0);
    dxf.writeLine(*dw, lineData, attributes);
 
    // DIMENSION:
    DL_DimensionData dimData(10.0,                  // def point (dimension line pos)
                             50.0,
                             0.0,
                             0,                     // text pos (irrelevant if flag 0x80 (128) set for type
                             0,
                             0.0,
                             0x1,                   // type: aligned with auto text pos (0x80 NOT set)
                             8,                     // attachment point: bottom center
                             2,                     // line spacing: exact
                             1.0,                   // line spacing factor
                             "",                    // text
                             "Standard",            // style
                             0.0,                   // text angle
                             1.0,                   // linear factor
                             1.0);                  // dim scale

    DL_DimAlignedData dimAlignedData(10.0,          // extension point 1
                                     5.0,
                                     0.0,
                                     30.0,          // extension point 2
                                     5.0,
                                     0.0);

    dxf.writeDimAligned(*dw, dimData, dimAlignedData, attributes);
 
    // end section ENTITIES:
    dw->sectionEnd();
    dxf.writeObjects(*dw, "MY_OBJECTS");
    dxf.writeObjectsEnd(*dw);
 
    dw->dxfEOF();
    dw->close();
    delete dw;
 
    return 0;
}

DialogResult CDxfMaker::IsFileInUse(String^ filePath)
{
	if (!File::Exists(filePath))
		return DialogResult::Ignore;
	try
	{
		StreamReader^ reader = gcnew StreamReader(File::Open(filePath, FileMode::Open, FileAccess::ReadWrite));

	//	using (StreamReader^ reader = gcnew StreamReader(File::Open(filePath, FileMode::Open, FileAccess::ReadWrite)))
		{
			reader->Close();
			return DialogResult::Ignore;
		}
	}
	catch  (IOException^ ex)
	{
		String^ st = "The file" + filePath + " may be in use by another open application! Press\n Retry Button To open another file\n Or Arbort Button to stop writing dxf file\n Or Ignore Button (if you can close the file) to continue";
		DialogResult result = MessageBox::Show(st, "WRITING AUTOCAD DXF FILE", MessageBoxButtons::AbortRetryIgnore);
		
		if (result == DialogResult::Abort)
		{
			return DialogResult::Abort;
		}
		else if (result == DialogResult::Ignore)
		{
			return DialogResult::Ignore;
		}
		else if (result == DialogResult::Retry)
		{
			return DialogResult::Retry;
		}

		return DialogResult::Ignore;
	}
}
void CDxfMaker::WriteAutoCadDXF(DataTable^ dataIable, int& iStartRow, int& iEndRow, Dictionary<String^, Object^>^ objectList, AutoCadHeader ah)
{
	#pragma region Variables
					// Dictionary Part
		String^ m_DistanceUnit = objectList["DistanceUnit"]->ToString();
	String^ m_CoordinatesOrigin = objectList["CoordinatesOrigin"]->ToString();
	String^ m_RefPlanNo = objectList["RefPlanNo"]->ToString();
	String^ m_PlanNo = objectList["PlanNo"]->ToString();
	String^ m_SurName = objectList["SurName"]->ToString();
	String^ m_TitleOfSurvey = objectList["TitleOfSurvey"]->ToString();
	String^ m_Locality = objectList["Locality"]->ToString();
	String^ m_LGA = objectList["LGA"]->ToString();
	String^ m_Spr = objectList["StateProvinceRegion"]->ToString();
	String^ m_DateOfSurvey = objectList["DateOfSurvey"]->ToString();
	int m_Scale = Convert::ToInt32(objectList["Scale"]->ToString());
	double m_dbTextSize = m_Scale / 500 * Convert::ToDouble(objectList["dbTextSize"]->ToString());
	double m_beaconIdTextSize = m_Scale / 500 * Convert::ToDouble(objectList["beaconIdTextSize"]->ToString());
	double m_coordTextSize = m_Scale / 500 * Convert::ToDouble(objectList["coordTextSize"]->ToString());
	double m_PlanNoTextSize = m_Scale / 500 * Convert::ToDouble(objectList["PlanNoTextSize"]->ToString());
	double m_SurNameTextSize = m_Scale / 500 * Convert::ToDouble(objectList["SurNameTextSize"]->ToString());
	double m_DateTextSize = m_Scale / 500 * Convert::ToDouble(objectList["DateTextSize"]->ToString());
	double m_TitleTextSize = m_Scale / 500 * Convert::ToDouble(objectList["TitleTextSize"]->ToString());
	double m_TitleBuddyTextSize = m_Scale / 500 * Convert::ToDouble(objectList["TitleBuddyTextSize"]->ToString());
	double m_PointStyle = Convert::ToDouble(objectList["PointStyle"]->ToString());
	double m_OrientTextSize = m_Scale / 500 * Convert::ToDouble(objectList["OrientTextSize"]->ToString());
	double m_ScaleTextSize = m_Scale / 500 * Convert::ToDouble(objectList["ScaleTextSize"]->ToString());
	double m_AreaListingTextSize = m_Scale / 500 * Convert::ToDouble(objectList["AreaListingTextSize"]->ToString());
	double m_AreaTextSize = m_Scale / 500 * Convert::ToDouble(objectList["AreaTextSize"]->ToString());
	double m_OrPlanItemsTextSize = m_Scale / 500 * Convert::ToDouble(objectList["OrPlanItemsTextSize"]->ToString());
	double m_BlockPlotTextSize = m_Scale / 500 * Convert::ToDouble(objectList["BlockPlotTextSize"]->ToString());
	double m_BorderGap = Convert::ToDouble(objectList["BorderGap"]->ToString());
	double m_GridIntervalX = Convert::ToDouble(objectList["GridIntervalX"]->ToString());
	double m_GridIntervalY = Convert::ToDouble(objectList["GridIntervalY"]->ToString());
	int tShowArea = Convert::ToUInt16(objectList["ShowArea"]->ToString());
	bool m_ShowArea = Convert::ToBoolean(tShowArea);
	tShowArea = Convert::ToUInt16(objectList["ShowAreaList"]->ToString());
	bool m_ShowAreaList = Convert::ToBoolean(tShowArea);
	String^ linearUnit = objectList["DistanceUnit"]->ToString();
	String^ SurveyorsAddress = objectList["SurveyorsAdd"]->ToString();
	int iVergePlot = Convert::ToUInt16(objectList["VergePlot"]->ToString());
	bool m_bVergePlot = Convert::ToBoolean(iVergePlot);
	double m_vergeGap = Convert::ToDouble(objectList["textBoxVergeGap"]->ToString());
	short vergeolorIndex = 1;

	#pragma endregion Public Variables

	#pragma region OpeningFile

	OpenFileDialog^ openFileDialog1 = gcnew OpenFileDialog;
	openFileDialog1->InitialDirectory = "c:\\";
	openFileDialog1->Filter = "Data Exchange Format Files (*.dxf)|*.dxf|All Files (*.*)|*.*";
	openFileDialog1->FilterIndex = 1;
	openFileDialog1->RestoreDirectory = true;
	openFileDialog1->Title = "Opening DXF File";
	openFileDialog1->FileName = "DXFOutput.dxf";
	openFileDialog1->ShowHelp = true;
	openFileDialog1->CheckFileExists = false;
	openFileDialog1->AddExtension = true;

	String^ myDXFFile = "";
OpenFile:
	if (openFileDialog1->ShowDialog() == DialogResult::OK)
	{
		myDXFFile = openFileDialog1->FileName;
	}
	DialogResult result = IsFileInUse(myDXFFile);
	switch (result)
	{
	case DialogResult::Ignore:
		break;
	case DialogResult::Abort:
		return;
	case DialogResult::Retry:
		goto OpenFile;
	}
#pragma endregion

#pragma region Declarations
		ArrayList^ PointhasBnPlotted = gcnew ArrayList();
	ArrayList^ LinehasBnPlotted = gcnew ArrayList();
	HeaderVariables^ header = gcnew HeaderVariables();
	header->PdMode = (PointShape)ah.pointShape;
	header->PdSize = ah.pointSize;
	header->AcadVer = (DxfVersion)ah.ACadVsersion;
	header.AUprec = 2;
	header.AUnits = (AngleUnitType)1;
	//AngleDirection.CW;
	DxfDocument mydxf = new DxfDocument(header);

	CreateDXFFile createdxf = new CreateDXFFile();
	List<double> xc = new List<double>();
	List<double> yc = new List<double>();

	createdxf.DxfBegin(mydxf);
	String str;
	double minX = 0.0, minY = 0.0, maxX = 0.0, maxY = 0.0;
	double x1, y1, z1, x2, y2, z2;
	double X, Y;
	float nPts;
	String fPoint, pointId, distance;
	String strArea, block, plot;
	Geometrical geom = new Geometrical();
	ArrayList plotList = new ArrayList(), blockList = new ArrayList(), areaList = new ArrayList();
	bool bmaxmin = true;
	bool bpointGrid = false;
	bool btagPoint = false;
	string[] tag = { "", "", "" };
	string tagString = "";
	int rs = iStartRow;//iEndRow;
	int arearowstart = 0;
	// Declare variables for DataColumn and DataRow objects.
	DataRow row, nextrow, xyRow = null;
	#endregion


}
