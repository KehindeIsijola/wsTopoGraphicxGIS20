#include "stdafx.h"
#include "CreateDxfFile.h"
#include "dl_entities.h"

CCreateDxfFile::CreateDxfFile()
{
	ArrayList^ mLayers = gcnew ArrayList();
	{
#pragma region layerArray
		mLayers->Add("0");
		mLayers->Add("Border");
		mLayers->Add("BearingsDistances");
		mLayers->Add("BoundaryLine");
		mLayers->Add("ConnectionLines");
		mLayers->Add("TitleText");
		mLayers->Add("SurveyorsSignature");
		mLayers->Add("PlanNumber");
		mLayers->Add("ExternalDetails");
		mLayers->Add("GridLines");
		mLayers->Add("BeaconID");
		mLayers->Add("Coordinates");
		mLayers->Add("CoordinatesOrigin");
		mLayers->Add("Area");
		mLayers->Add("AreaListing");
		mLayers->Add("AreaInsidePlots");
		mLayers->Add("PlotIds");
		mLayers->Add("PlotIdsInsidePlots");
		mLayers->Add("PointMarker");
		mLayers->Add("Orientation");
		mLayers->Add("ScaleText");
		mLayers->Add("ScaleGraphics");
		mLayers->Add("SurveyorsName");
		mLayers->Add("RefPlanNo");
		mLayers->Add("SurveyorsAddress");
		mLayers->Add("ExistingRoads");
		mLayers->Add("ProposedRoads");
		mLayers->Add("ExpressRoads");
		mLayers->Add("OtherRoads");
		mLayers->Add("Drainages");
		mLayers->Add("OtherItems");
		mLayers->Add("PointFeturesLayer");
		mLayers->Add("SurveyBeaconLayers");
		//	mLayers->Add("YetToImplemented7"
		//	mLayers->Add("YetToImplemented8");
		//	mLayers->Add("YetToImplemented9");
#pragma endregion

	}

}

CCreateDxfFile::~CreateDxfFile()
{

}
        /// <summary>
        /// 
        /// </summary> 
        /// <param name="dxf"></param>
void CCreateDxfFile::DxfBegin(DL_Dxf dxf, String^ dxfFile)
        {
            
	DL_WriterA* dw = dxf.out(dxfFile, DL_Codes::AC1015);
	// section header:
	dxf.writeHeader(*dw);
	dw->sectionEnd();

	// section tables:
	dw->sectionTables();

	// VPORT:
	dxf.writeVPort(*dw);
	// LAYER:
#pragma region LayersTable
	dw->tableLayers(1);
	dxf.writeLayer(
		*dw,
		DL_LayerData("0", 0),
		DL_Attributes("", 1, 0x00ff0000, 15, "CONTINUOUS"));
	
	dxf.writeLayer(*dw, DL_LayerData("Border", 0),
		DL_Attributes("Border", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("BearingsDistances", 0),
		DL_Attributes("BearingsDistances", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("BoundaryLine", 0),
		DL_Attributes("BoundaryLine", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("ConnectionLines", 0),
		DL_Attributes("ConnectionLines", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("TitleText", 0),
		DL_Attributes("TitleText", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("SurveyorsSignature", 0),
		DL_Attributes("SurveyorsSignature", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("PlanNumber", 0),
		DL_Attributes("PlanNumber", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("ExternalDetails", 0),
		DL_Attributes("ExternalDetails", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("GridLine", 0),
		DL_Attributes("GridLine", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("BeaconID", 0),
		DL_Attributes("BeaconID", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("Coordinates", 0),
		DL_Attributes("Coordinates", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("CoordinatesOrigin", 0),
		DL_Attributes("CoordinatesOrigin", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("Area", 0),
		DL_Attributes("Area", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("AreaListing", 0),
		DL_Attributes("AreaListing", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("AreaInsidePlots", 0),
		DL_Attributes("AreaInsidePlots", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("PlotIds", 0),
		DL_Attributes("PlotIds", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("PlotIdsInsidePlots", 0),
		DL_Attributes("PlotIdsInsidePlots", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("PointMarker", 0),
		DL_Attributes("PointMarker", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("Orientation", 0),
		DL_Attributes("Orientation", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("ScaleText", 0),
		DL_Attributes("ScaleText", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("ScaleGraphics", 0),
		DL_Attributes("ScaleGraphics", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("RefPlanNo", 0),
		DL_Attributes("RefPlanNo", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("SurveyorsName", 0),
		DL_Attributes("SurveyorsName", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("SurveyorsAddress", 0),
		DL_Attributes("SurveyorsSddress", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("ExistingRoads", 0),
		DL_Attributes("ExistingRoads", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("ProposedRoads", 0),
		DL_Attributes("ProposedRoads", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("ExpressRoads", 0),
		DL_Attributes("ExpressRoads", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("OtherRoads", 0),
		DL_Attributes("OtherRoads", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("Drainages", 0),
		DL_Attributes("Drainages", 1, 0x00ff0000, 15, "CONTINUOUS"));


	dxf.writeLayer(*dw, DL_LayerData("SurveyBeaconLayers", 0),
		DL_Attributes("SurveyBeaconLayers", 1, 0x00ff0000, 15, "CONTINUOUS"));

	dxf.writeLayer(*dw, DL_LayerData("OtherItems", 0),
		DL_Attributes("OtherItems", 1, 0x00ff0000, 15, "CONTINUOUS"));
	dw->tableEnd();
#pragma endregion



  //          Block block = new Block("Model_Space");
  //          dxf.Blocks.Add(block);
  //          block = new Block("Paper_Space");
  //          dxf.Blocks.Add(block);
  //          block = new Block("Paper_Space0");
  //          dxf.Blocks.Add(block);

            
        }

        /// <summary>
        /// 
        /// </summary>
        /// <param name="dxf"></param>
        /// <param name="dxfFile"></param>
        /// <param name="AutoCadVersion"></param>
		void CCreateDxfFile::DxfEnd(DL_Dxf dxf, String^ dxfFile, DL_Codes::version)
		{
			DL_WriterA* dw = dxf.out(dxFile, DL_Codes::AC1015);
	
			dw->dxfEOF();
			dw->close();
			MessageBox::Show("File saved as " + dxfFile);
        }

        /// <summary>
        /// 
        /// </summary>
        /// <param name="x">x-coordinate of point</param>
        /// <param name="y">y-coordinate of point</param>
        /// <param name="dxf">DxfDocument object</param>
        /// <param name="iColor">iColor is the color of point</param>
        /// <param name="layer">layer is layer property of point</param>
		void CCreateDxfFile::DrawPoint(double x, double y, DL_Dxf dxf, String^ dxfFile, DL_Codes::color iColor, DL_Attributes layerA)
		{
			DL_WriterA* dw = dxf.out(dxFile, DL_Codes::AC1015);
			// ENTITIES:
			dw->sectionEntities();

			DL_Attributes attributes = layerA;
			DL_PointData pointData(x, y, 0);
			dxf.writePoint(*dw, pointData, attributes);
			// write all entities in model space:
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x1">starting x-coordinate of pointx</param>
        /// <param name="y1">starting y-coordinate of point</param>
        /// <param name="x2">ending x-coordinate of point</param>
        /// <param name="y2">ending y-coordinate of point</param>
        /// <param name="dxf">Dxf Document Object</param>
        /// <param name="iColor">Colour of line</param>
        /// <param name="layer">Layer object</param>
        void CCreateDxfFile::DrawLine(double x1, double y1, double x2, double y2, DL_Dxf dxf, String^ dxfFile, DL_Codes::color iColor, DL_Attributes layerA)
        {
			// ENTITIES:
			DL_WriterA* dw = dxf.out(dxFile, DL_Codes::AC1015);
			dw->sectionEntities();

			DL_Attributes attributes = layerA;
			DL_LineData lineData(x1, y1, 0, x2, y2, 0);
			dxf.writeLine(*dw, lineData, attributes);
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="text">text object to draw</param>
        /// <param name="x1">starting x-coordinate of text rectangle</param>
        /// <param name="y1">starting y-coordinate of text rectangle</param>
        /// <param name="x2">ending x-coordinate of text rectangle</param>
        /// <param name="y2">ending y-coordinate of text rectangle</param>
        /// <param name="th">height of text object</param>
        /// <param name="dxf">Dxf Document Object</param>
        /// <param name="iColor">Colour of text object</param>
        /// <param name="layer">Layer object</param>
        void CCreateDxfFile::DrawDimensionbd(String^ text, double x1, double y1, double x2, double y2, double th, DL_Dxf dxf, String^ dxfFile, DL_Codes::color iColor, DL_Attributes layerA)
        {
			// DIMENSION:
			DL_DimensionData dimData(x1, y1, 0,
				x2, y2, 0,
				1,
				5,// middle centre
				1,
				0.25,
				text,
				const std::string& style,
				double angle,
				double linearFactor = 1.0,
				double dimScale = 1.0) :
				dpx(dpx), dpy(dpy), dpz(dpz),
				mpx(mpx), mpy(mpy), mpz(mpz),
				type(type),
				attachmentPoint(attachmentPoint),
				lineSpacingStyle(lineSpacingStyle),
				lineSpacingFactor(lineSpacingFactor),
				text(text),
				style(style),
				angle(angle),
				linearFactor(linearFactor),
				dimScale(dimScale) {

			}
			// DIMENSION:
			DL_DimensionData dimData(x1,                  // def point (dimension line pos)
				y1,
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

			/*! X Coordinate of definition point. */
			double dpx;
			/*! Y Coordinate of definition point. */
			double dpy;
			/*! Z Coordinate of definition point. */
			double dpz;
			/*! X Coordinate of middle point of the text. */
			double mpx;
			/*! Y Coordinate of middle point of the text. */
			double mpy;
			/*! Z Coordinate of middle point of the text. */
			double mpz;
			/**
			 * Dimension type.
			 *
			 * 0   Rotated, horizontal, or vertical
			 * 1   Aligned
			 * 2   Angular
			 * 3   Diametric
			 * 4   Radius
			 * 5   Angular 3-point
			 * 6   Ordinate
			 * 64  Ordinate type. This is a bit value (bit 7)
			 *     used only with integer value 6. If set,
			 *     ordinate is X-type; if not set, ordinate is
			 *     Y-type
			 * 128 This is a bit value (bit 8) added to the
			 *     other group 70 values if the dimension text
			 *     has been positioned at a user-defined
			 *    location rather than at the default location
			 */
			int type;
			/**
			 * Attachment point.
			 *
			 * 1 = Top left, 2 = Top center, 3 = Top right,
			 * 4 = Middle left, 5 = Middle center, 6 = Middle right,
			 * 7 = Bottom left, 8 = Bottom center, 9 = Bottom right,
			 */
			int attachmentPoint;
			/**
			 * Line spacing style.
			 *
			 * 1 = at least, 2 = exact
			 */
			int lineSpacingStyle;
			/**
			 * Line spacing factor. 0.25 .. 4.0
			 */
			double lineSpacingFactor;
			/**
			 * Text string.
			 *
			 * Text string entered explicitly by user or null
			 * or "<>" for the actual measurement or " " (one blank space).
			 * for supressing the text.
			 */
			std::string text;
			DL_DimensionData dimData(x1, y1,                  // def point (dimension line pos)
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
			Vector2 p1 = new Vector2(x1, y1);
            Vector2 p2 = new Vector2(x2, y2);
            AlignedDimension dim = new AlignedDimension(p1, p2, 0)
            {
                Layer = dxf.Layers[mLayers[(int)layer]->ToString()],
                Color = iColor,
                Offset = 0,
                UserText = text,
                LineSpacingFactor = 2,
               
   
                
            };

/*
/// <summary>
    /// 
    /// </summary>
    public class CreateDXFFile
    {


            DimensionStyle style = new DimensionStyle("MyStyle");
            // the style properties DIMBLK and DIMSAH has been deleted, now they will be handle automatically when the style DimArrow1 and DimArrow2 point to the same block,
            // remember two blocks are considered equal if both have the same name
            // sample:
            style.DimArrow1 = DimensionArrowhead.None;
            style.DimArrow2 = style.DimArrow1;
            style.LeaderArrow = DimensionArrowhead.Box;
            style.DimScaleOverall = 2.0;
            dim.Style = style;
            // any style override added to the list will override the default value defined in the dimension or leader style.
            // they work as way as the DimensionStyle and there is one DimensionStyleOverrideType per each DimensionStyle property
            // there is one exception:
            // the dimension style properties DIMBLK and DIMSAH are not available.
            // the overrides always make use of the DIMBLK1 and DIMBLK2 setting the DIMSAH to true even when both arrow ends are the same.
            // we can add a dimension style override from its type and value, internally a new DimensionStyleOverride will be created from both arguments
            //         dim.StyleOverrides.Add(DimensionStyleOverrideType.DimLineColor, AciColor.Blue);
            // or creating the DimensionStyleOverride first and adding it
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.ArrowSize, style.ArrowSize * 5.0));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.ExtLine1Off, true));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.ExtLine2Off, true));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.TextHeight,  th));
     //       dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DimScaleOverall, 2.0));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DecimalSeparator, '.'));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.SuppressLinearLeadingZeros, false));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.SuppressLinearTrailingZeros, false));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DimLineOff, true));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DimArrow1, null));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DimLineLineweight, Lineweight.W0));
            dxf.AddEntity(dim);
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x1"></param>
        /// <param name="y1"></param>
        /// <param name="x2"></param>
        /// <param name="y2"></param>
        /// <param name="dxf"></param>
        /// <param name="iColor"></param>
        /// <param name="layer"></param>
        public void DrawSolid(double x1, double y1, double x2, double y2, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {

            Solid solid = new Solid();
            //       solid.Layer.Name = mLayers[(int)layer]->ToString();
            solid.Layer = dxf.Layers[mLayers[(int)layer]->ToString()];
            solid.Color = iColor;
            solid.FirstVertex = new Vector2(x1, y1);
            solid.SecondVertex = new Vector2(x2, y1);
            solid.ThirdVertex = new Vector2(x1, y2);
            solid.FourthVertex = new Vector2(x2, y2);
            dxf.AddEntity(solid);
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="radius"></param>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="dxf"></param>
        /// <param name="iColor"></param>
        /// <param name="layer"></param>
        public void DrawCircle(double radius, double x, double y, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {
            Vector2 p1 = new Vector2(x, y);
            Circle circle = new Circle(p1, radius);
            //   circle.Layer.Name = mLayers[(int)layer]->ToString();
            circle.Layer = dxf.Layers[mLayers[(int)layer]->ToString()];
            dxf.AddEntity(circle);
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="th"></param>
        /// <param name="rot"></param>
        /// <param name="text"></param>
        /// <param name="dxf"></param>
        /// <param name="iColor"></param>
        /// <param name="layer"></param>
        public void DrawText(double x, double y, double th, double rot, string text, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {
            Text texts = new Text(text, new Vector2(x, y), 0.8);
            // texts.Layer.Name = mLayers[(int)layer]->ToString();
            texts.Layer = dxf.Layers[mLayers[(int)layer]->ToString()];
            texts.Color = iColor;
            texts.Rotation = rot;
            texts.Height = th;
            texts.Value = text;
            dxf.AddEntity(texts);

        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x1"></param>
        /// <param name="y1"></param>
        /// <param name="x2"></param>
        /// <param name="y2"></param>
        /// <param name="du"></param>
        /// <param name="GridX"></param>
        /// <param name="GridY"></param>
        /// <param name="dxf"></param>
        /// <param name="iColor"></param>
        /// <param name="layer"></param>
        /// <returns></returns>
        public int DXFGridLines(double x1, double y1, double x2, double y2, string du, double GridX, double GridY, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {

            int nSpacesX = (int)((x2 - x1) / GridX + 0.5);
            int nSpacesY = (int)((y2 - y1) / GridY + 0.5);
            double y3 = y1 + GridY * nSpacesY;
            double x3 = x1 + GridX * nSpacesX;
            x3 = x3 > x2 ? x2 : x3;
            y3 = y3 > y2 ? y2 : y3;

            DrawLine(x1, y1, x1, y3, dxf, iColor, layer);
            DrawLine(x1, y3, x3, y3, dxf, iColor, layer);
            DrawLine(x3, y3, x3, y1, dxf, iColor, layer);
            DrawLine(x1, y1, x3, y1, dxf, iColor, layer);
            double x31, y31;

            for (int i = 1; i <= nSpacesY; i++)
            {
                double nn = (double)i;
                y31 = y1 + (GridY * nn);
                y31 = y31 > y2 ? y2 : y31;
                DrawLine(x1, y31, x3, y31, dxf, iColor, layer);
            }

            for (int i = 1; i <= nSpacesX; i++)
            {
                double nn = (double)i;
                x31 = x1 + (GridX * nn);
                x31 = x31 > x2 ? x2 : x31;
                DrawLine(x31, y1, x31, y3, dxf, iColor, layer);
            }

            double size = 2.0;
            string Title5;
            for (int i = 0; i <= nSpacesY; i++)
            {
                double nn = (double)i;
                y31 = y1 + (GridY * nn);
                y31 = y31 > y2 ? y2 : y31;
                Title5 = string.Format("{0:F0}" + du + "N", y31);
                DrawText(x1 - 11.0, y31, size, 0.0, Title5, dxf, iColor, layer);// right
                DrawText(x3, y31, size, 0.0, Title5, dxf, iColor, layer);// left
            }

            for (int i = 0; i <= nSpacesX; i++)
            {
                double nn = (double)i;
                x31 = x1 + (GridX * nn);
                x31 = x31 > x2 ? x2 : x31;
                Title5 = string.Format("{0:F0}" + du + "E", x31);
                DrawText(x31, y3 - 1.0, size, -90.0, Title5, dxf, iColor, layer);// up
                DrawText(x31, y1 + 2.5, size, 90.0, Title5, dxf, iColor, layer);// down
            }
            return 5;
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="minX"></param>
        /// <param name="minY"></param>
        /// <param name="maxX"></param>
        /// <param name="maxY"></param>
        /// <param name="du"></param>
        /// <param name="dxf"></param>
        /// <param name="iColor"></param>
        /// <param name="layer"></param>
        /// <returns></returns>
        public bool DrawPointGrid(double x, double y, double minX, double minY, double maxX, double maxY, string du, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {

            DrawLine(x, y, minX, y, dxf, iColor, layer);
            DrawLine(x, y, maxX, y, dxf, iColor, layer);
            DrawLine(x, y, x, minY, dxf, iColor, layer);
            DrawLine(x, y, x, maxY, dxf, iColor, layer);

            double size = 2.0;
            string Title5;
            Title5 = string.Format("{0:F3}" + du + "N", y);
            DrawText(maxX - 16.0, y+0.5, size, 0.0, Title5, dxf, iColor, layer);

            Title5 = string.Format("{0:F3}" + du + "E", x);
            DrawText(x-0.5, minY + 1.0, size, 90.0, Title5, dxf, iColor, layer);
            return true;
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="maxY"></param>
        /// <param name="th"></param>
        /// <param name="np"></param>
        /// <param name="dxf"></param>
        /// <param name="iColor"></param>
        /// <param name="layer"></param>
        /// <returns></returns>
        public bool DrawNorthPoint(double x, double y, double maxY, double th,  string np, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {

            DrawLine(x, maxY, x - 4.0, maxY - 4.0, dxf, iColor, layer);
            DrawLine(x - 4.0, maxY - 4.0, x + 8.0, maxY - 4.0, dxf, iColor, layer);
            DrawText(x + 1.0, maxY - 4, th, 0.0, np, dxf, iColor, layer);

            return true;
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="rad"></param>
        /// <param name="th"></param>
        /// <param name="np"></param>
        /// <param name="dxf"></param>
        /// <param name="iColor"></param>
        /// <param name="layer"></param>
        /// <returns></returns>
        public bool DrawNorthPoint2(double x, double y, double rad, double th, string np, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {
            double XT = x - 2.0;
            double YT = y - 2.0;

            DrawCircle(rad, x, y, dxf, iColor, layer);
            DrawText(XT + 1.0, YT, th, 0.0, np, dxf, iColor, layer);

            return true;
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x1"></param>
        /// <param name="y1"></param>
        /// <param name="x2"></param>
        /// <param name="y2"></param>
        /// <param name="dxf"></param>
        /// <param name="iColor"></param>
        /// <param name="layer"></param>
        /// <returns></returns>
        public int DXFBorder(double x1, double y1, double x2, double y2, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {

            //plot border round the plan
            //     x1,y2                       x2, y2
            //      ____________________________
            //		|                          |
            //		|                          |
            //		|                          |
            //		|      map border          |
            //      |                          |
            //      |                          |
            //      |                          |
            //      |__________________________|
            //      x1, y1                      x2, y1

            DrawLine(x1, y1, x1, y2, dxf, iColor, layer);
            DrawLine(x1, y2, x2, y2, dxf, iColor, layer);
            DrawLine(x2, y2, x2, y1, dxf, iColor, layer);
            DrawLine(x1, y1, x2, y1, dxf, iColor, layer);

            string Title1 = "AutoCad Plotting Of TogoGraphicxGIS Output ";
            double size = 1.20;
            DrawText(x1, y2 + 23, size, 0.0, Title1, dxf, iColor, layer);
            string Title2 = "CopyRight: Kehinde O. A. Isijola, 2015";
            double yDelta = y1 - 30;
            DrawText(x1, y2 + 18, size, 0.0, Title2, dxf, iColor, layer);
            string dateCreate = DateTime.UtcNow.ToLongDateString();
            DrawText(x1, y2 + 13, size, 0.0, dateCreate, dxf, iColor, layer);
            string Title4 = "Eastings";
            size = 2.0;
            DrawText(x1 + 6, y2 - 5.0, size, 0.0, Title4, dxf, iColor, layer);
            string Title7 = " Northings";
            DrawText(x1 + 1, y2 - 3.0, size, -90.0, Title7, dxf, iColor, layer);
            return 5;
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="th"></param>
        /// <param name="rot"></param>
        /// <param name="text"></param>
        /// <param name="dxf"></param>
        /// <param name="iColor"></param>
        /// <param name="layer"></param>
        public void DrawMText(double x, double y, double th, double rot, string text, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {

            TextStyle style = new TextStyle("Arial");
            Vector2 p1 = new Vector2(x, y);
            MText texts = new MText(p1, th, 4.0, style);
            texts.Layer = dxf.Layers[mLayers[(int)layer]->ToString()];
            texts.Value = text;
            texts.Height = th;
            texts.Rotation = rot;
            dxf.AddEntity(texts);
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="th"></param>
        /// <param name="rot"></param>
        /// <param name="textArray"></param>
        /// <param name="dxf"></param>
        /// <param name="iColor"></param>
        /// <param name="layer"></param>
        public void DrawTitleBlockMText(double x, double y, double th, double rot, ArrayList textArray, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {

            //xData sample
            XData xdata = new XData(new ApplicationRegistry("netDxf"));
            xdata.XDataRecord.Add(new XDataRecord(XDataCode.String, "extended data with netDxf"));
            xdata.XDataRecord.Add(XDataRecord.OpenControlString);
            xdata.XDataRecord.Add(new XDataRecord(XDataCode.WorldSpacePositionX, 0.0));
            xdata.XDataRecord.Add(new XDataRecord(XDataCode.WorldSpacePositionY, 0.0));
            xdata.XDataRecord.Add(new XDataRecord(XDataCode.WorldSpacePositionZ, 0.0));
            xdata.XDataRecord.Add(XDataRecord.CloseControlString);

            //text
            TextStyle style = new TextStyle("Times.ttf");
            MText mText = new MText(new Vector2(x, y), 1.0f, 100.0f, style);
            mText.Layer = dxf.Layers[mLayers[(int)layer]->ToString()];
            mText.Rotation = rot;
            mText.LineSpacingFactor = 1.0;
            mText.ParagraphHeightFactor = 1.0;

            MTextFormattingOptions options = new MTextFormattingOptions(mText.Style);
            mText.AttachmentPoint = MTextAttachmentPoint.TopCenter;
            options.Underline = true;
            for(int i = 0; i < textArray.Count; i++)
            {
                if (i == 2)
                {
                    options.Bold = true;
                    mText.Height = 1.5;
                }
                else
                {
                    options.Bold = false;
                    mText.Height = 1.0;

                }
                textArray[2]->ToString().Replace(";", "\\P");
               mText.Write(textArray[i]->ToString());
               mText.EndParagraph();
              }
            //options.HeightPercentage = 2.5;
            //options.Color = AciColor.Red;
            //options.Overstrike = true;
            //options.Underline = true;
            //options.FontFile = "times.ttf";
            //options.ObliqueAngle = 15;
            //options.CharacterSpacePercentage = 2.35;
            //options.WidthFactor = 1.8;

            //for unknown reasons the aligment doesn't seem to change anything
            //mText.Write("Formatted text", options);
            //options.Aligment = MTextFormattingOptions.TextAligment.Center;
            //mText.Write("Center", options);
            //options.Aligment = MTextFormattingOptions.TextAligment.Top;
            //mText.Write("Top", options);
            //options.Aligment = MTextFormattingOptions.TextAligment.Bottom;
            //mText.Write("Bottom", options);

            mText.XData.Add(xdata);

                dxf.AddEntity(mText);

        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="th"></param>
        /// <param name="rot"></param>
        /// <param name="textArray"></param>
        /// <param name="dxf"></param>
        /// <param name="iColor"></param>
        /// <param name="layer"></param>
        public void DrawAddressBlockMText(double x, double y, double th, double rot, ArrayList textArray, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {

            TextStyle style = new TextStyle("Arial");
            Vector2 p1 = new Vector2(x, y);
            MText mText = new MText(p1, th, 40.0, style);
            mText.Layer = dxf.Layers[mLayers[(int)layer]->ToString()];
            mText.Rotation = rot;
            MTextFormattingOptions options = new MTextFormattingOptions(mText.Style);
            mText.AttachmentPoint = MTextAttachmentPoint.TopCenter;

            for (int i = 0; i < textArray.Count; i++)
            {
                mText.Write(textArray[i]->ToString());
                mText.EndParagraph();
            }
            dxf.AddEntity(mText);
        }
 /// <summary>
 /// 
 /// </summary>
 /// <param name="x"></param>
 /// <param name="y"></param>
 /// <param name="th"></param>
 /// <param name="rot"></param>
 /// <param name="textArray"></param>
 /// <param name="dxf"></param>
 /// <param name="iColor"></param>
 /// <param name="layer"></param>
        public void DrawBlockMText(double x, double y, double th, double rot, ArrayList textArray, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {

            TextStyle style = new TextStyle("Arial");
            Vector2 p1 = new Vector2(x, y);
            MText mText = new MText(p1, th, 40.0, style);
            mText.Layer = dxf.Layers[mLayers[(int)layer]->ToString()];
            mText.Rotation = rot;
            MTextFormattingOptions options = new MTextFormattingOptions(mText.Style);
            mText.AttachmentPoint = MTextAttachmentPoint.TopCenter;

            for (int i = 0; i < textArray.Count; i++)
            {
                mText.Write(textArray[i]->ToString());
                mText.EndParagraph();
            }
            dxf.AddEntity(mText);
        }
/// <summary>
/// 
/// </summary>
/// <param name="X"></param>
/// <param name="Y"></param>
/// <param name="th"></param>
/// <param name="rot"></param>
/// <param name="Scale"></param>
/// <param name="dxf"></param>
/// <param name="iColor"></param>
/// <param name="layer"></param>
        public void DrawScaleGraphics(double X, double Y, double th, double rot, int Scale, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {
            float l = 1.0f;
            DrawLine(X, Y - 21.0, X + 35.0, Y - 21.0, dxf, iColor, layer);// draw horizontals
            DrawLine(X, Y - 22, X + 35.0, Y - 22.0, dxf, iColor, layer);
            string s;
            bool drawsolid = false;
            double x1 = X, y1 = Y - 21.0, x2 = X, y2 = Y - 22.0;
            for (int i = 0; i <= 8; i++)
            {
                DrawLine(X, Y - 20.5, X, Y - 22.0, dxf, iColor, layer);//draw verticals

                if (i == 0)
                {
                    l = 0.5f;
                    s = string.Format("{0:F0}m", Scale / 100.0); s.Trim();
                    drawsolid = true;
                }
                else if (i == 1)
                {
                    l = 0.5f;
                    s = string.Format("{0:F1}m", Scale / 200.0); s.Trim();
                    drawsolid = false;
                }
                else if (i == 2)
                {
                    l = 1.0f;// i == 2, 3, 4, etc
                    s = string.Format("{0:F0}m", (int)0 * (Scale / 100.0)); s.Trim();
                    drawsolid = true;
                }
                else// 3,4
                {
                    l = 1.0f;// i == 2, 3, 4, etc
                    s = string.Format("{0:F0}m", (int)((i - 2) * Scale / 100.0)); s.Trim();
                    drawsolid = !drawsolid;
                    if (i == 8)
                        drawsolid = false;

                }

                DrawText(X, Y - 20.0, th, 90.0, s, dxf, iColor, layer);
                X = X + l * Scale / 100.0;
                x2 = x1 + l * Scale / 100.0;
                if (drawsolid)
                    DrawSolid(x1, y1, x2, y2, dxf, iColor, layer);
                x1 = x1 + l * Scale / 100.0;
            }

        }
/// <summary>
/// 
/// </summary>
/// <param name="x1"></param>
/// <param name="y1"></param>
/// <param name="x2"></param>
/// <param name="y2"></param>
/// <param name="th"></param>
/// <param name="rot"></param>
/// <param name="txtString"></param>
/// <param name="dxf"></param>
/// <param name="iColor"></param>
/// <param name="layer"></param>
        public void DrawTaggedLines(double x1, double y1, double x2, double y2, double th, double rot, string txtString, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {
            DrawLine(x1, y1, x2, y2, dxf, iColor, layer);// draw horizontals
            DrawText(x1, y1, th, rot, txtString, dxf, iColor, layer);

        }

        /// <summary>
        /// 
        /// </summary>
        /// <param name="xc"></param>
        /// <param name="yc"></param>
        /// <param name="mX"></param>
        /// <param name="mY"></param>
        /// <param name="vergeGap"></param>
        /// <param name="dxf"></param>
        /// <param name="iColor"></param>
        /// <param name="layer"></param>

#pragma warning disable IDE0060 // Remove unused parameter
        public void DrawVerged(List<double> xc, List<double> yc, double mX, double mY, double vergeGap, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
#pragma warning restore IDE0060 // Remove unused parameter
        {

            double x1, y1, x2, y2;
            double xv1, yv1, xv2, yv2;
            double xm = 0.0, ym = 0.0;
            Geometrical geom = new Geometrical();
            for (int c = 0; c < xc.Count-1; c++)
            {
                xm += xc[c]/xc.Count-1;// Can as well use yc.Count
                ym += yc[c]/xc.Count-1;
            }
            // compute coordintes
            for (int i = 0; i < xc.Count - 1; i++)
            {
                x1 = xc[i];
                y1 = yc[i];
                x2 = xc[i + 1];
                y2 = yc[i + 1];
                angle dms1 = new angle(geom.BearingFromXY(xm, ym, x1, y1));
                angle dms2 = new angle(geom.BearingFromXY(xm, ym, x2, y2));
                double d1 = geom.DistanceFromXY(xm, ym, x1, y1) - vergeGap;
                double d2 = geom.DistanceFromXY(xm, ym, x2, y2) - vergeGap;
                xv1 = xm + d1 * Math.Cos(dms1.radianValue);
                xv2 = xm + d2 * Math.Cos(dms2.radianValue);
                yv1 = ym + d1 * Math.Sin(dms1.radianValue);
                yv2 = ym + d2 * Math.Sin(dms2.radianValue);
                DrawLine(xv1, yv1, xv2, yv2, dxf, iColor, layer);
            }
        }
        public void DrawTaggedPoint(double x1, double y1, double th, double rot, string txtString, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {
            DrawPoint(x1, y1, dxf, iColor, layer);
            DrawText(x1, y1, th, rot, txtString, dxf, iColor, layer);

        }
    }
/// <summary>
/// 
/// </summary>
*/