using System;
using System.Windows.Forms;
//using System.Collections.Generic;
using System.Data;
//using System.Diagnostics;
using System.Drawing;
//using System.Text;
using netDxf;
using netDxf.Blocks;
//using netDxf.Collections;
using netDxf.Entities;
using netDxf.Header;
//using netDxf.Objects;
using netDxf.Tables;
//using netDxf.Units;
//using Attribute = netDxf.Entities.Attribute;
//using Image = netDxf.Entities.Image;
using Point = netDxf.Entities.Point;
//using Trace = netDxf.Entities.Trace;
using System.Collections;
using System.IO;
using System.Collections.Generic;

namespace kicDxfDoc
{
    public enum LAYERSTYPE
    {
        layer_none = 0,
        layer_border,
        layer_bearingsDistances,// distance and bearing
        layer_boundaryLine,
        layer_connection,
        layer_titleText,// texts of titles
        layer_signature,// surveyors signture
        layer_planNo,// plan number, dates, etc
        layer_externalDetails,// details 
        layer_gridLines,// gridlines
        layer_beaconId,
        layer_coordinates,
        layer_CoordinatesOrigin,
        layer_area,
        layer_areaListing,
        layer_AreaInsidePlots,
        layer_plotIds,
        layer_plotIdsInsidePlots,
        layer_PointMarker,
        layer_orientaion,
        layer_Scaletext,
        layer_Scalegraphics,
        layer_RefrencePlanNo,
        layer_SurName,
        layer_SurveyorsAddress,
        layer_ExistingRoads,
        layer_ProposedRoads,
        layer_ExpressRoads,
        layer_OtherRoads,
        layer_Drainages,
        layer_OItemsLayer,
        layer_ToBeImplemented8,
        layer_ToBeImplemented9,
    };
    public enum ACADIndices
    {
        BorderGap = 0,
        PlanNo,
        SurName,
        TitleOfSurvey,
        Locality,
        LGA,
        StateProvinceRegion,
        DateOfSurvey,
        Scale,
        dbTextSize,
        beaconIdTextSize,
        coordTextSize,
        PlanNoTextSize,
        SurNameTextSize,
        DateTextSize,
        TitleTextSize,
        TitleBuddyTextSize,
        PointStyle,
        OrientTextSize,
        ScaleTextSize,
        BlockPlotTextSize,
        GridIntervalY,
        GridIntervalX,
        ShowArea,
        AreaListingTextSize,
        AreaTextSize,
        OrPlanItemsTextSize,
        RefPlanNo,
        Designation,
        DistanceUnit,
        CoordinatesOrigin,
        SurveyorsAddress,
        VergePlot,
        VergeGap
    }

    public class Program
    {


    public Program()
    {
    }

    private static DialogResult IsFileInUse(string filePath)
        {
            if (!File.Exists(filePath))
                return DialogResult.Ignore;
            try
            {
                using (StreamReader reader = new StreamReader(File.Open(filePath, FileMode.Open, FileAccess.ReadWrite)))
                {
                    reader.Close();
                    return DialogResult.Ignore;
                }
            }
            catch(IOException ex)
            {
                String st ="The file" + filePath + " may be in use by another open application! Press\n Retry Button To open another file\n Or Arbort Button to stop writing dxf file\n Or Ignore Button (if you can close the file) to continue";
                DialogResult result = MessageBox.Show(st, "WRITING AUTOCAD DXF FILE", MessageBoxButtons.AbortRetryIgnore);
                if(result == DialogResult.Abort)
                {
                    return DialogResult.Abort;
                }
                else if(result == DialogResult.Ignore)
                {
                    return DialogResult.Ignore;
                }
                else if(result == DialogResult.Retry)
                {
                    return DialogResult.Retry;
                }

                return DialogResult.Ignore;
            }
        }

    public void WriteAutoCadDXF(ref DataTable dataIable, ref int iStartRow, ref int iEndRow, ref ArrayList ACPL, ref int ACadVersion)
        {
            #region Variables
            string m_DistanceUnit = ACPL[(int)ACADIndices.DistanceUnit].ToString();
            string m_CoordinatesOrigin = ACPL[(int)ACADIndices.CoordinatesOrigin].ToString();
            string m_RefPlanNo = ACPL[(int)ACADIndices.RefPlanNo].ToString();
            string m_PlanNo = ACPL[(int)ACADIndices.PlanNo].ToString();
            string m_SurName = ACPL[(int)ACADIndices.SurName].ToString();
            string m_TitleOfSurvey = ACPL[(int)ACADIndices.TitleOfSurvey].ToString();
            string m_Locality = ACPL[(int)ACADIndices.Locality].ToString();
            string m_LGA = ACPL[(int)ACADIndices.LGA].ToString();
            string m_Spr = ACPL[(int)ACADIndices.StateProvinceRegion].ToString();
            string m_DateOfSurvey = ACPL[(int)ACADIndices.DateOfSurvey].ToString();
            int m_Scale = Convert.ToInt32(ACPL[(int)ACADIndices.Scale].ToString());
            double m_dbTextSize = Convert.ToDouble(ACPL[(int)ACADIndices.dbTextSize].ToString());
            double m_beaconIdTextSize = Convert.ToDouble(ACPL[(int)ACADIndices.beaconIdTextSize].ToString());
            double m_coordTextSize = Convert.ToDouble(ACPL[(int)ACADIndices.coordTextSize].ToString());
            double m_PlanNoTextSize = Convert.ToDouble(ACPL[(int)ACADIndices.PlanNoTextSize].ToString());
            double m_SurNameTextSize = Convert.ToDouble(ACPL[(int)ACADIndices.SurNameTextSize].ToString());
            double m_DateTextSize = Convert.ToDouble(ACPL[(int)ACADIndices.DateTextSize].ToString());
            double m_TitleTextSize = Convert.ToDouble(ACPL[(int)ACADIndices.TitleTextSize].ToString());
            double m_TitleBuddyTextSize = Convert.ToDouble(ACPL[(int)ACADIndices.TitleBuddyTextSize].ToString());
            double m_PointStyle = Convert.ToDouble(ACPL[(int)ACADIndices.PointStyle].ToString());
            double m_OrientTextSize = Convert.ToDouble(ACPL[(int)ACADIndices.OrientTextSize].ToString());
            double m_ScaleTextSize = Convert.ToDouble(ACPL[(int)ACADIndices.ScaleTextSize].ToString());
            double m_AreaListingTextSize = Convert.ToDouble(ACPL[(int)ACADIndices.AreaListingTextSize].ToString());
            double m_AreaTextSize = Convert.ToDouble(ACPL[(int)ACADIndices.AreaTextSize].ToString());
            double m_OrPlanItemsTextSize = Convert.ToDouble(ACPL[(int)ACADIndices.OrPlanItemsTextSize].ToString());
            double m_BlockPlotTextSize = Convert.ToDouble(ACPL[(int)ACADIndices.BlockPlotTextSize].ToString());
            double m_BorderGap = Convert.ToDouble(ACPL[(int)ACADIndices.BorderGap].ToString());
            double m_GridIntervalX = Convert.ToDouble(ACPL[(int)ACADIndices.GridIntervalX].ToString());
            double m_GridIntervalY = Convert.ToDouble(ACPL[(int)ACADIndices.GridIntervalY].ToString());
            int tShowArea = Convert.ToUInt16(ACPL[(int)ACADIndices.ShowArea].ToString());
            bool m_ShowArea = Convert.ToBoolean(tShowArea);
            string linearUnit = ACPL[(int)ACADIndices.DistanceUnit].ToString();
            string SurveyorsAddress = ACPL[(int)ACADIndices.SurveyorsAddress].ToString();
            int iVergePlot = Convert.ToUInt16(ACPL[(int)ACADIndices.VergePlot].ToString());
            bool m_bVergePlot = Convert.ToBoolean(iVergePlot);
            double m_vergeGap =  Convert.ToDouble(ACPL[(int)ACADIndices.VergeGap].ToString());
            short vergeolorIndex = 1;
            #endregion Public Variables

            #region OpeningFile
            DxfVersion AutoCadVersion = (DxfVersion)ACadVersion;
            OpenFileDialog openFileDialog1 = new OpenFileDialog
            {
                InitialDirectory = "c:\\",
                Filter = "Data Exchange Format Files (*.dxf)|*.dxf|All Files (*.*)|*.*",
                FilterIndex = 1,
                RestoreDirectory = true,
                Title = "Opening DXF File",
                FileName = "DXFOutput.dxf",
                ShowHelp = true,
                CheckFileExists = false,
                AddExtension = true
            };

            String myDXFFile = "";
OpenFile:
            if (openFileDialog1.ShowDialog() == DialogResult.OK)
            {
                myDXFFile = openFileDialog1.FileName;
            }
            DialogResult result = IsFileInUse(myDXFFile);
            switch (result)
            {
                case DialogResult.Ignore:
                        break;
                case DialogResult.Abort:
                     return;
                case DialogResult.Retry:
                        goto OpenFile;
            }
            #endregion

            #region Declarations
            ArrayList PointhasBnPlotted = new ArrayList();
            ArrayList LinehasBnPlotted = new ArrayList();
            HeaderVariables header = new HeaderVariables();
            DxfDocument mydxf = new DxfDocument(header);
            CreateDXFFile createdxf = new CreateDXFFile();
            List<double> xc = new List<double>();
            List<double> yc = new List<double>();

            createdxf.DxfBegin(mydxf);
            String str;
            double minX = 0.0, minY = 0.0, maxX = 0.0, maxY = 0.0;
            int rs = 0;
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
            rs = iStartRow;//iEndRow;
            int arearowstart = 0;
            // Declare variables for DataColumn and DataRow objects.
            DataRow row, nextrow, xyRow = null;
            #endregion

            #region Plotting
            while (rs < iEndRow)
            {
                row = dataIable.Rows[rs];
                fPoint = row["PointId"].ToString();
                do
                {
                    row = dataIable.Rows[rs];
                    xyRow = dataIable.Rows[rs];
                    fPoint = row["PointId"].ToString();
                    // check for tagging;
                    tagString = row["NotesAndComments"].ToString();
                    tag = tagString.Split('_'); tagString = tag[0];
                    btagPoint = !String.IsNullOrEmpty(tagString) || tagString == "*";
                    rs++;
                }
                while (String.IsNullOrEmpty(fPoint) || fPoint == "PointId" || btagPoint);
                rs--;
                pointId = fPoint; pointId.Trim();
                X = 0.0; Y = 0.0; nPts = 0.0F;
                arearowstart = rs; xc.Clear(); yc.Clear();
                do
                {// copy Z, N, E
                    row = dataIable.Rows[rs];
                    nextrow = dataIable.Rows[rs + 1];
                    str = row["Height"].ToString();
                    z1 = String.IsNullOrEmpty(str) ? 0.0 : Convert.ToDouble(str);
                    str = row["Northing"].ToString();
                    y1 = String.IsNullOrEmpty(str) ? 0.0 : Convert.ToDouble(str);
                    str = row["Easting"].ToString();
                    x1 = String.IsNullOrEmpty(str) ? 0.0 : Convert.ToDouble(str);
                    xc.Add(x1);
                    yc.Add(y1);
                    // check for tagging;
                    tagString = row["NotesAndComments"].ToString();
                    tag = tagString.Split('_'); tagString = tag[0];
                    btagPoint = !String.IsNullOrEmpty(tagString) || tagString == "*";

                    if (!btagPoint)
                    {
                        if (bmaxmin)
                        {
                            minX = x1;
                            minY = y1;
                            maxX = x1;
                            maxY = y1;
                            bmaxmin = false;
                        }
                        else
                        {
                            minX = Math.Min(minX, x1);
                            minY = Math.Min(minY, y1);
                            maxX = Math.Max(maxX, x1);
                            maxY = Math.Max(maxY, y1);
                        }
                        X += x1;
                        Y += y1;
                        nPts++;
                    }
      //              createdxf.DrawPoint(x1, y1, mydxf, AciColor.ByLayer, LAYERTYPES.layer_beaconId);
                    String thisline = pointId + nextrow["PointId"].ToString(); thisline.Trim();
                    String thislineagain = nextrow["PointId"].ToString() + pointId;

                    str = nextrow["Height"].ToString();
                    z2 = String.IsNullOrEmpty(str) ? 0.0 : Convert.ToDouble(str);
                    str = nextrow["Northing"].ToString();
                    y2 = String.IsNullOrEmpty(str) ? 0.0 : Convert.ToDouble(str);
                    str = nextrow["Easting"].ToString();
                    x2 = String.IsNullOrEmpty(str) ? 0.0 : Convert.ToDouble(str);



                    angle dms = new angle(geom.BearingFromXY(x1, y1, x2, y2));
                    angle rot = new angle(geom.AntiClockwiseAngleFromXY(x1, y1, x2, y2));
                    distance = string.Format("{0:F3}" + linearUnit, geom.DistanceFromXY(x1, y1, x2, y2));

                    if (btagPoint)// drawing lines tagged as Road, Drain, etc
                    {
                        double tagsize = 0.8;
                        string txtString = "";
                        switch (tagString)
                        {
                            case "PRoad":
                                txtString = "PROPOSED ROAD";
                                createdxf.DrawTaggedLines(x1, y1, x2, y2, tagsize, rot.degreeValue, txtString, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_ProposedRoads);
                                break;
                            case "ERoad":
                                txtString = "EXISTING ROAD";
                                createdxf.DrawTaggedLines(x1, y1, x2, y2, tagsize, rot.degreeValue, txtString, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_ExistingRoads);
                                break;
                            case "NRoad":
                                txtString = tag[1];
                                createdxf.DrawTaggedLines(x1, y1, x2, y2, tagsize, rot.degreeValue, txtString, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_ExistingRoads);
                                break;
                            case "ExpRoad":
                                txtString = tag[1];
                                createdxf.DrawTaggedLines(x1, y1, x2, y2, tagsize, rot.degreeValue, txtString, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_ExpressRoads);
                                break;
                            case "CDrain":
                                txtString = "cd";
                                createdxf.DrawTaggedLines(x1, y1, x2, y2, tagsize, rot.degreeValue, txtString, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_Drainages);
                                break;

                        }
                        continue;
                    }

                    String bds = dms.rtodms(dms.radianValue) + "\\X" + distance;

                    if (LinehasBnPlotted.Contains(thisline) == false && LinehasBnPlotted.Contains(thislineagain) == false) // Hunt for thisline or thislineagain
                    {
                        createdxf.DrawLine(x1, y1, x2, y2, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_boundaryLine);
                        createdxf.DrawDimensionbd(bds, x1, y1, x2, y2, m_dbTextSize, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_boundaryLine);

                        LinehasBnPlotted.Add(thisline);
                    }

                    if (PointhasBnPlotted.Contains(pointId) == false)
                    {
                        createdxf.DrawPoint(x1, y1, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_PointMarker);
                        createdxf.DrawText(x1 - 1.0, y1 - 1.0, m_beaconIdTextSize, rot.degreeValue + 90.0, pointId, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_beaconId);
                        PointhasBnPlotted.Add(pointId);
                    }

                    rs = rs + 1;
                    if (rs > iEndRow - 1)
                        break;
                    row = dataIable.Rows[rs];
                    pointId = row["PointId"].ToString();

                } while (fPoint != pointId.ToString());// end doloop

                if (/*rs < RowEnd - 1 ||*/ m_ShowArea)
                {// for every plot write
                 //    double area = geom.Area(dataIable, arearowstart, rs, 3, 4);
                    DataRow row1 = dataIable.Rows[rs - 3];
                    plot = row1["NotesAndComments"].ToString(); plot.Trim();



                    DataRow row2 = dataIable.Rows[rs - 4];
                    block = row2["NotesAndComments"].ToString(); block.Trim();
                    DataRow row3 = dataIable.Rows[rs];
                    strArea = row3["NotesAndComments"].ToString(); strArea.Trim();


                    createdxf.DrawText(X / nPts, Y / nPts - 1, m_BlockPlotTextSize, 0.0, block, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_plotIdsInsidePlots);
                    createdxf.DrawText(X / nPts, Y / nPts - 3, m_BlockPlotTextSize, 0.0, plot, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_plotIdsInsidePlots);
                    createdxf.DrawText(X / nPts, Y / nPts - 5, m_BlockPlotTextSize, 0.0, strArea, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_AreaInsidePlots);

                    plotList.Add(plot); blockList.Add(block); areaList.Add(strArea);
                    if (m_bVergePlot)
                        createdxf.DrawVerged(xc, yc, X / nPts, Y / nPts, m_vergeGap, mydxf, AciColor.FromCadIndex(vergeolorIndex), LAYERSTYPE.layer_boundaryLine);
                    vergeolorIndex++;
                    if (vergeolorIndex > 7)
                        vergeolorIndex = 1;
                }


                rs++;
            }// end whileloop
            #endregion

            PaperSize ps = new PaperSize();

ChangeScale:
            double xw = (maxX - minX) * 1000 / m_Scale;
            double yw = (maxY - minY) * 1000 / m_Scale;
            Size size = ps.GetPaperSize(xw, yw);//paper size gap in millimetre
            if (size.IsEmpty)
            {
                m_Scale *= 2;
                goto ChangeScale;
           }

            double gapx = size.Width * m_Scale / 1000.0;// drawing unit
            double gapy = size.Height * m_Scale / 1000.0;
            maxY = maxY + m_GridIntervalY;
            minY = minY - m_GridIntervalY;
            maxX = maxX + m_GridIntervalX;///float(ps.m_StandardSize);
            minX = minX - m_GridIntervalX;///float(ps.m_StandardSize);// centre plotting along east-west

            int nSpacesX = (int)((maxX - minX) / m_GridIntervalX + 0.5);
            int nSpacesY = (int)((maxY - minY) / m_GridIntervalY + 0.5);
            maxY = minY + nSpacesY * m_GridIntervalY;
            maxX = minX + nSpacesX * m_GridIntervalX;
            double pointGridX = 0.0;
            double pointGridY = 0.0;
            ArrayList BlockString = new ArrayList();

            #region normal area
            BlockString.Clear();
            X = minX + gapx * 0.8;///float(ps.m_StandardSize);//40.0;
            if (bpointGrid)
                if (Math.Abs(minX - pointGridX) < Math.Abs(maxX - pointGridX))
                    X = pointGridX + gapx * 0.80;

            if (plotList.Count <= 3)
            {
                for (int i = 0; i < plotList.Count; i++)
                    BlockString.Add(plotList[i].ToString() + " " + areaList[i].ToString());

                createdxf.DrawBlockMText(X+10, maxY - 18.0, m_AreaTextSize, 0.0, BlockString, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_area);
                //xyRow = dataIable.Rows[arearowstart];
                //            str = xyRow["Height"].ToString();
                //            z1 = String.IsNullOrEmpty(str) ? 0.0 : Convert.ToDouble(str);
                str = xyRow["Northing"].ToString();
                y1 = String.IsNullOrEmpty(str) ? 0.0 : Convert.ToDouble(str);
                str = xyRow["Easting"].ToString();
                x1 = String.IsNullOrEmpty(str) ? 0.0 : Convert.ToDouble(str);
                pointGridX = x1;
                pointGridY = y1;
                bpointGrid = createdxf.DrawPointGrid(x1, y1, minX, minY, maxX, maxY, m_DistanceUnit, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_OItemsLayer);
            }
            #endregion normal area

            #region BorderGridLines

            float bG = (float)(m_BorderGap + ps.m_StandardSize);
            createdxf.DXFGridLines(minX, minY, maxX, maxY, m_DistanceUnit, m_GridIntervalX, m_GridIntervalY, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_gridLines);
            //plot border round the plan
            //     minX-bG, maxY+bG               minX+bG, maxY+bG
            //      ____________________________
            //		|                          |
            //		|                          |
            //		|                          |
            //		|      map border          |
            //      |      bG = border Gap     |
            //      |                          |
            //      |                          |
            //      |__________________________|
            //      minX-bG, maxY-bG             maxX+bG, minY-bG
            createdxf.DXFBorder(minX - bG, minY - bG, maxX + bG, maxY + bG, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_border);
            #endregion BorderGridLines
            #region Area Listing


            BlockString.Clear();
            int blockIndex = 0;
            X = minX - m_BorderGap * 0.8;///float(ps.m_StandardSize);//40.0;
            Y = maxY - 10.0;//p30

            if (plotList.Count > 3)
            {

                while (blockIndex < plotList.Count)
                {
                    block = blockList[blockIndex].ToString();
                    BlockString.Add(block);// adding Block ID

                    do
                    {
                        blockIndex++;
                        BlockString.Add(plotList[blockIndex].ToString() + ":" + areaList[blockIndex].ToString());
                    } while (block != blockList[blockIndex].ToString());
                    blockIndex++;
                }
                createdxf.DrawBlockMText(X, Y, m_AreaListingTextSize, 0, BlockString, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_areaListing);
            }
            #endregion  Area Listing
            string s;
            #region titleblock
            X = minX + gapx * 0.4;///float(ps.m_StandardSize);//40.0;
            Y = maxY - 2.0;//p30
            if (bpointGrid)
                if (Math.Abs(minX - pointGridX) < Math.Abs(maxX - pointGridX))
                    X = pointGridX + (maxX - minX) / 4.0;
            // write title block
            BlockString.Clear();
            s = "PLAN SHEWING PROPERTY";
            BlockString.Add(s);
            s = "SAID TO BELONG TO";
            BlockString.Add(s);
            s = m_TitleOfSurvey; s = !string.IsNullOrEmpty(s) ? s : "Kehinde Isijola And Co";
            BlockString.Add(s);
            s = m_Locality; s = !string.IsNullOrEmpty(s) ? s : "Kehinde Isijola Avenue, Mowe";
            BlockString.Add(s);
            s = m_LGA; s = !string.IsNullOrEmpty(s) ? s : "Obafemi-Owode LGA";
            BlockString.Add(s);
            s = m_Spr; s = !string.IsNullOrEmpty(s) ? s : "Ogun State";
            BlockString.Add(s);
            s = string.Format("{0}{1:F0}", "Scale: 1:", m_Scale);
            BlockString.Add(s);

            createdxf.DrawTitleBlockMText(X, Y, m_TitleTextSize, 0.0, BlockString, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_titleText);
            #endregion// titleblock
            #region graphic scale
            X = minX + gapx * 0.8;///float(ps.m_StandardSize);//40.0;
            if (bpointGrid)
                if (Math.Abs(minX - pointGridX) < Math.Abs(maxX - pointGridX))
                    X = pointGridX + gapx * 0.20;

            createdxf.DrawScaleGraphics(X, maxY - 4.0, m_ScaleTextSize, 90.0, m_Scale, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_Scalegraphics);
            m_CoordinatesOrigin = "ORIGIN: " + m_CoordinatesOrigin;
            createdxf.DrawText(X, maxY - 15.0, m_OrPlanItemsTextSize, 0.0, m_CoordinatesOrigin, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_CoordinatesOrigin);
            #endregion// graphic scale
            #region north point
            s = "U. N.";
            // write north point and some details
            if (bpointGrid)
                createdxf.DrawNorthPoint(pointGridX, pointGridY, maxY, 2.0, s, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_orientaion);
            else
                createdxf.DrawNorthPoint2(maxX - 1.0, maxY - 1.0, 6.0, 2.0, s, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_orientaion);
            #endregion// north point

            #region SurveyorsAddress
            X = minX + gapx * 0.8;///float(ps.m_StandardSize);//40.0;
            if (bpointGrid)
                if (Math.Abs(minX - pointGridX) < Math.Abs(maxX - pointGridX))
                    X = pointGridX + gapx * 0.20;
            string[] SurAddress = SurveyorsAddress.Split(':');
            BlockString.Clear();
            foreach (string ss in SurAddress)
            {
                BlockString.Add(ss);
            }

            createdxf.DrawAddressBlockMText(minX + 10.0, minY + 20.0, m_OrPlanItemsTextSize, 0.0, BlockString, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_SurveyorsAddress);
            #endregion

            #region RefPlan
            X = minX + gapx * 0.8;///float(ps.m_StandardSize);//40.0;
            if (bpointGrid)
               if (Math.Abs(minX - pointGridX) < Math.Abs(maxX - pointGridX))
                   X = pointGridX + gapx * 0.20;
            m_RefPlanNo = "Reference Plan No.: " + m_RefPlanNo;
            createdxf.DrawText(X, maxY - 17.0, m_OrPlanItemsTextSize, 0.0, m_RefPlanNo, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_RefrencePlanNo);
            #endregion
            #region surveyor Signature
            BlockString.Clear();
            // plan no, surveyor etc
            Y = minY + 9.0;
            s = "PLAN NO.";
            BlockString.Add(s);
            s = m_PlanNo; s = !string.IsNullOrEmpty(s) ? s : "OG/0807/2012/54";
            BlockString.Add(s);
            createdxf.DrawBlockMText(minX + 10.0, minY + 9.0, m_PlanNoTextSize, 0.0, BlockString, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_planNo);
            BlockString.Clear();

            s = m_SurName; s = !string.IsNullOrEmpty(s) ? s : "Kehinde O. A. Isijola, FNIS";
            BlockString.Add(s);
            s = "Registered Surveyor"; s = !string.IsNullOrEmpty(s) ? s : "Registered Surveyor";
            BlockString.Add(s);
            s = m_DateOfSurvey; s = !string.IsNullOrEmpty(s) ? s : DateTime.UtcNow.ToLongDateString();
            BlockString.Add(s);
            createdxf.DrawBlockMText(maxX - 20.0, minY + 9.0, m_SurNameTextSize, 0.0, BlockString, mydxf, AciColor.ByLayer, LAYERSTYPE.layer_signature);
            #endregion// surveyor Signature


        createdxf.DxfEnd(mydxf, myDXFFile, AutoCadVersion);
        blockList.Clear();
        areaList.Clear();
        plotList.Clear();
        BlockString.Clear();

    }
    }

    public class CreateDXFFile
    {

        ArrayList mLayers = new ArrayList();


        public CreateDXFFile()
        {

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
            mLayers.Add("CoordinatesOrigin");
            mLayers.Add("Area");
            mLayers.Add("AreaListing");
           	mLayers.Add("AreaInsidePlots");
            mLayers.Add("PlotIds");
            mLayers.Add("PlotIdsInsidePlots");
            mLayers.Add("PointMarker");
            mLayers.Add("Orientation");
            mLayers.Add("ScaleText");
            mLayers.Add("ScaleGraphics");
            mLayers.Add("SurveyorsName");
            mLayers.Add("RefPlanNo");
            mLayers.Add("SurveyorsAddress");
            mLayers.Add("ExistingRoads");
            mLayers.Add("ProposedRoads");
            mLayers.Add("ExpressRoads");
            mLayers.Add("OtherRoads");
            mLayers.Add("Drainages");
            mLayers.Add("OtherItems");
            //	mLayers.Add("YetToImplemented5");
            //	mLayers.Add("YetToImplemented6");
            //	mLayers.Add("YetToImplemented7"
            //	mLayers.Add("YetToImplemented8");
            //	mLayers.Add("YetToImplemented9");
        }
        public void DxfBegin(DxfDocument dxf)
        {
            Layer layer1 = new Layer("0");//1
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("Border");//2
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("BearingsDistances");//3;
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("BoundaryLine");//4
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("ConnectionLines");//5
            layer1.Color = AciColor.Blue;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("TitleText");//6
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("SurveyorsSignature");//7
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("PlanNumber");//8
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("ExternalDetails");//9
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("GridLines");//10
            layer1.Color = AciColor.Blue;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W0;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("BeaconID");//11
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("Coordinates");//12
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("CoordinatesOrigin");//13
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("Area");//14
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("AreaListing");//15
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("AreaInsidePlots");//23
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("PlotIds");//16
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("PlotIdsInsidePlots");//16
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("PointMarker");//17
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("Orientation");//18
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("ScaleText");//19
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("ScaleGraphics");//20
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("RefPlanNo");//21
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("SurveyorsName");//22
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("SurveyorsAddress");//23
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("ExistingRoads");//24
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.DashDot;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("ProposedRoads");//25
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("ExpressRoads");//25
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("OtherRoads");//25
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("Drainages");//26
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.DashDot;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("OtherItems");//23
            layer1.Color = AciColor.Default;
            layer1.Linetype = Linetype.Continuous;
            layer1.Lineweight = Lineweight.W100;
            dxf.Layers.Add(layer1);


            Block block = new Block("Model_Space");
            dxf.Blocks.Add(block);
            block = new Block("Paper_Space");
            dxf.Blocks.Add(block);
            block = new Block("Paper_Space0");
            dxf.Blocks.Add(block);
        }
        public void DxfEnd(DxfDocument dxf, string dxfFile, DxfVersion AutoCadVersion)
        {
            dxf.DrawingVariables.AcadVer = AutoCadVersion;// DxfVersion.AutoCad2010;
            dxf.Save(dxfFile);
        }
        public void DrawPoint(double x, double y, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {

            // write all entities in model space:
            Point point = new Point(x, y, 0.0);
            point.Layer = dxf.Layers[mLayers[(int)layer].ToString()];
            dxf.AddEntity(point);
        }
        public void DrawLine(double x1, double y1, double x2, double y2, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {
            Vector2 p1 = new Vector2(x1, y1);
            Vector2 p2 = new Vector2(x2, y2);
            Line line = new Line(p1, p2);
            line.Layer = dxf.Layers[mLayers[(int)layer].ToString()];
            //         line.Lineweight = Lineweight.W100; // 1.0 mm

            dxf.AddEntity(line);
        }
        public void DrawDimensionbd(string text, double x1, double y1, double x2, double y2, double th, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {
            Vector2 p1 = new Vector2(x1, y1);
            Vector2 p2 = new Vector2(x2, y2);
            AlignedDimension dim = new AlignedDimension(p1, p2, 0);
            dim.Layer = dxf.Layers[mLayers[(int)layer].ToString()];
            dim.Color = iColor;
            dim.Offset = 0;
            dim.UserText = text;

            DimensionStyle style = new DimensionStyle("MyStyle");
            // the style properties DIMBLK and DIMSAH has been deleted, now they will be handle automatically when the style DimArrow1 and DimArrow2 point to the same block,
            // remember two blocks are considered equal if both have the same name
            // sample:
            style.DimArrow1 = DimensionArrowhead.None;
            style.DimArrow2 = style.DimArrow1;
            style.LeaderArrow = DimensionArrowhead.Box;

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
            //dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DimSuffix, "m"));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DecimalSeparator, '.'));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.SuppressLinearLeadingZeros, false));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.SuppressLinearTrailingZeros, false));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DimLineOff, true));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DimArrow1, null));
            //    dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DimArrow2, DimensionArrowhead.ArchitecturalTick));
            //     dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DimLineLinetype, Linetype.Dashed));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DimLineLineweight, Lineweight.W0));
            //     dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DimAngularUnits, AngleUnitType.DegreesMinutesSeconds));
            // to properly add the code use the scape sequence "\\" or use a verbatim string
            //     dim.UserText = @"My Value: <>\XSecondLine";
            dxf.AddEntity(dim);
        }
        public void DrawSolid(double x1, double y1, double x2, double y2, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {

            Solid solid = new Solid();
            //       solid.Layer.Name = mLayers[(int)layer].ToString();
            solid.Layer = dxf.Layers[mLayers[(int)layer].ToString()];
            solid.Color = iColor;
            solid.FirstVertex = new Vector2(x1, y1);
            solid.SecondVertex = new Vector2(x2, y1);
            solid.ThirdVertex = new Vector2(x1, y2);
            solid.FourthVertex = new Vector2(x2, y2);
            dxf.AddEntity(solid);
        }
        public void DrawCircle(double radius, double x, double y, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {
            Vector2 p1 = new Vector2(x, y);
            Circle circle = new Circle(p1, radius);
            //   circle.Layer.Name = mLayers[(int)layer].ToString();
            circle.Layer = dxf.Layers[mLayers[(int)layer].ToString()];
            dxf.AddEntity(circle);
        }
        public void DrawText(double x, double y, double th, double rot, string text, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {
            Text texts = new Text(text, new Vector2(x, y), 0.8);
            // texts.Layer.Name = mLayers[(int)layer].ToString();
            texts.Layer = dxf.Layers[mLayers[(int)layer].ToString()];
            texts.Color = iColor;
            texts.Rotation = rot;
            texts.Height = th;
            texts.Value = text;
            dxf.AddEntity(texts);

        }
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
        public bool DrawNorthPoint(double x, double y, double maxY, double th,  string np, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {

            DrawLine(x, maxY, x - 4.0, maxY - 4.0, dxf, iColor, layer);
            DrawLine(x - 4.0, maxY - 4.0, x + 8.0, maxY - 4.0, dxf, iColor, layer);
            DrawText(x + 1.0, maxY - 4, th, 0.0, np, dxf, iColor, layer);

            return true;
        }
        public bool DrawNorthPoint2(double x, double y, double rad, double th, string np, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {
            double XT = x - 2.0;
            double YT = y - 2.0;

            DrawCircle(rad, x, y, dxf, iColor, layer);
            DrawText(XT + 1.0, YT, th, 0.0, np, dxf, iColor, layer);

            return true;
        }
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
        public void DrawMText(double x, double y, double th, double rot, string text, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {

            TextStyle style = new TextStyle("Arial");
            Vector2 p1 = new Vector2(x, y);
            MText texts = new MText(p1, th, 4.0, style);
            texts.Layer = dxf.Layers[mLayers[(int)layer].ToString()];
            texts.Value = text;
            texts.Height = th;
            texts.Rotation = rot;
            dxf.AddEntity(texts);
        }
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
            mText.Layer = dxf.Layers[mLayers[(int)layer].ToString()];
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
                textArray[2].ToString().Replace(";", "\\P");
               mText.Write(textArray[i].ToString());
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
        public void DrawAddressBlockMText(double x, double y, double th, double rot, ArrayList textArray, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {

            TextStyle style = new TextStyle("Arial");
            Vector2 p1 = new Vector2(x, y);
            MText mText = new MText(p1, th, 40.0, style);
            mText.Layer = dxf.Layers[mLayers[(int)layer].ToString()];
            mText.Rotation = rot;
            MTextFormattingOptions options = new MTextFormattingOptions(mText.Style);
            mText.AttachmentPoint = MTextAttachmentPoint.TopCenter;

            for (int i = 0; i < textArray.Count; i++)
            {
                mText.Write(textArray[i].ToString());
                mText.EndParagraph();
            }
            dxf.AddEntity(mText);
        }
        public void DrawBlockMText(double x, double y, double th, double rot, ArrayList textArray, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {

            TextStyle style = new TextStyle("Arial");
            Vector2 p1 = new Vector2(x, y);
            MText mText = new MText(p1, th, 40.0, style);
            mText.Layer = dxf.Layers[mLayers[(int)layer].ToString()];
            mText.Rotation = rot;
            MTextFormattingOptions options = new MTextFormattingOptions(mText.Style);
            mText.AttachmentPoint = MTextAttachmentPoint.TopCenter;

            for (int i = 0; i < textArray.Count; i++)
            {
                mText.Write(textArray[i].ToString());
                mText.EndParagraph();
            }
            dxf.AddEntity(mText);
        }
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
        public void DrawTaggedLines(double x1, double y1, double x2, double y2, double th, double rot, string txtString, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {
            DrawLine(x1, y1, x2, y2, dxf, iColor, layer);// draw horizontals
            DrawText(x1, y1, th, rot, txtString, dxf, iColor, layer);

        }
        public void DrawVerged(List<double> xc, List<double> yc, double mX, double mY, double vergeGap, DxfDocument dxf, AciColor iColor, LAYERSTYPE layer)
        {

            double x1, y1, x2, y2;
            double xv1, yv1, xv2, yv2;
            Geometrical geom = new Geometrical();
            // compute coordintes
            for (int i = 0; i < xc.Count - 1; i++)
            {
                x1 = xc[i];
                y1 = yc[i];
                x2 = xc[i + 1];
                y2 = yc[i + 1];
                angle dms1 = new angle(geom.BearingFromXY(mX, mY, x1, y1));
                angle dms2 = new angle(geom.BearingFromXY(mX, mY, x2, y2));
                double d1 = geom.DistanceFromXY(mX, mY, x1, y1) - vergeGap;
                double d2 = geom.DistanceFromXY(mX, mY, x2, y2) - vergeGap;
                xv1 = mX + d1 * Math.Cos(dms1.radianValue);
                xv2 = mX + d2 * Math.Cos(dms2.radianValue);
                yv1 = mY + d1 * Math.Sin(dms1.radianValue);
                yv2 = mY + d2 * Math.Sin(dms2.radianValue);
                DrawLine(xv1, yv1, xv2, yv2, dxf, iColor, layer);
            }
        }
    }

    public class PaperSize
    {
        ArrayList m_paperWidths = new ArrayList();
        ArrayList m_paperLengths = new ArrayList();
        public int m_StandardSize;

    public PaperSize()
    {
	    m_paperWidths.Add(26);// A10 width
	    m_paperWidths.Add(37);// A9
	    m_paperWidths.Add(52);// A8
	    m_paperWidths.Add(74);// A7
	    m_paperWidths.Add(105);// A6
	    m_paperWidths.Add(148);// A5
	    m_paperWidths.Add(210);// A4
	    m_paperWidths.Add(297);// A3
	    m_paperWidths.Add(420);// A2
	    m_paperWidths.Add(594);// A1
	    m_paperWidths.Add(841);// A0 width
	    m_paperWidths.Add(1189);// A0L
	    m_paperWidths.Add(1682);// A0XL

	    m_paperLengths.Add(37);// A10 length
	    m_paperLengths.Add(52);
	    m_paperLengths.Add(74);
	    m_paperLengths.Add(105);
	    m_paperLengths.Add(148);
	    m_paperLengths.Add(210);
	    m_paperLengths.Add(297);
	    m_paperLengths.Add(420);
	    m_paperLengths.Add(594);
	    m_paperLengths.Add(841);
	    m_paperLengths.Add(1189);// A0 length
	    m_paperLengths.Add(1682);
	    m_paperLengths.Add(2378);
        m_StandardSize = 4;

}
    public Size GetPaperSize(double drgwidth, double drglength)
    {// returns standard paper size, in appropriate orientation, suitable for the drawing in mm
        double inSize;// size of drawing (drglength * drgwidth)
        double outSize;// size of paper 
        int i;
        for (i = 0; i < m_paperLengths.Count; i++)
        {
            outSize = Convert.ToDouble(m_paperLengths[i].ToString()) * Convert.ToDouble(m_paperWidths[i].ToString());
            inSize = drglength * drgwidth;
            if (outSize > inSize)
                break;
 //               MessageBox.Show(i.ToString() + "/" + m_paperLengths.Count.ToString());
        }
            if (i == m_paperLengths.Count)
            {
                m_StandardSize = -1;
                Size illegalpaperSize = new Size(0, 0);
                return illegalpaperSize;
            }
         m_StandardSize = i;
         int gapx = drgwidth < drglength ? Convert.ToInt32(m_paperWidths[i].ToString()) : Convert.ToInt32(m_paperLengths[i].ToString());
         int gapy = drglength > drgwidth ? Convert.ToInt32(m_paperLengths[i].ToString()) : Convert.ToInt32(m_paperWidths[i].ToString());
         Size paperSize = new Size(gapx, gapy);

        return paperSize;
    }
    }
}