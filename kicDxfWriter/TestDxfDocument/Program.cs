//using System.Text;
using netDxf;
using netDxf.Entities;
using netDxf.Header;
using netDxf.Objects;
using netDxf.Tables;
using netDxf.Units;
using System;
using System.Collections;
using System.Collections.Generic;
using System.Data;
using System.Drawing;
using System.IO;
using System.Windows.Forms;
using Point = netDxf.Entities.Point;
using Image = netDxf.Entities.Image;


namespace kicDxfDoc
{
    /// <summary>
    /// 
    /// </summary>
    public enum LAYERSTYPE
    {
        /// <summary>
        /// 
        /// </summary>
        layer_none = 0,
        /// <summary>
        /// 
        /// </summary>
        layer_border,
        /// <summary>
        /// 
        /// </summary>
        layer_bearingsDistances,// distance and bearing
        /// <summary>
        /// 
        /// </summary>
        layer_boundaryLine,
        /// <summary>
        /// 
        /// </summary>
        layer_connection,
        /// <summary>
        /// 
        /// </summary>
        layer_titleText,// texts of titles
        /// <summary>
        /// 
        /// </summary>
        layer_signature,// surveyors signture
        /// <summary>
        /// 
        /// </summary>
        layer_planNo,// plan number, dates, etc
        /// <summary>
        /// 
        /// </summary>
        layer_externalDetails,// details 
        /// <summary>
        /// 
        /// </summary>
        layer_gridLines,// gridlines
        /// <summary>
        /// 
        /// </summary>
        layer_beaconId,
        /// <summary>
        /// 
        /// </summary>
        layer_coordinates,
        /// <summary>
        /// 
        /// </summary>
        layer_CoordinatesOrigin,
        /// <summary>
        /// 
        /// </summary>
        layer_area,
        /// <summary>
        /// 
        /// </summary>
        layer_areaListing,
        /// <summary>
        /// 
        /// </summary>
        layer_AreaInsidePlots,
        /// <summary>
        /// 
        /// </summary>
        layer_plotIds,
        /// <summary>
        /// 
        /// </summary>
        layer_plotIdsInsidePlots,
        /// <summary>
        /// 
        /// </summary>
        layer_PointMarker,
        /// <summary>
        /// 
        /// </summary>
        layer_orientaion,
        /// <summary>
        /// 
        /// </summary>
        layer_Scaletext,
        /// <summary>
        /// 
        /// </summary>
        layer_Scalegraphics,
        /// <summary>
        /// 
        /// </summary>
        layer_RefrencePlanNo,
        /// <summary>
        /// 
        /// </summary>
        layer_SurName,
        /// <summary>
        /// 
        /// </summary>
        layer_SurveyorsAddress,
        /// <summary>
        /// 
        /// </summary>
        layer_ExistingRoads,
        /// <summary>
        /// 
        /// </summary>
        layer_ProposedRoads,
        /// <summary>
        /// 
        /// </summary>
        layer_ExpressRoads,
        /// <summary>
        /// 
        /// </summary>
        layer_OtherRoads,
        /// <summary>
        /// 
        /// </summary>
        layer_Drainages,
        /// <summary>
        /// 
        /// </summary>
        layer_OItemsLayer,
        /// <summary>
        /// 
        /// </summary>
        layer_PointFeturesLayer,
        /// <summary>
        /// 
        /// </summary>
        layer_SurveyBeaconLayers,
        /// <summary>
        /// 
        /// </summary>
        layer_SymbolObjectLayers,
        /// <summary>
        /// 
        /// </summary>
        layer_PathLayers,

        /// <summary>
        /// 
        /// </summary>
        layer_NotesOnPlan,
        /// <summary>
        /// 
        /// </summary>
        layer_Verging
    }
    /// <summary>
    /// 
    /// </summary>
    public enum ACADIndices
    {
        /// <summary>
        /// 
        /// </summary>
        BorderGap = 0,
        /// <summary>
        /// 
        /// </summary>
        PlanNo,
        /// <summary>
        /// 
        /// </summary>
        SurName,
        /// <summary>
        /// 
        /// </summary>
        TitleOfSurvey,
        /// <summary>
        /// 
        /// </summary>
        Locality,
        /// <summary>
        /// 
        /// </summary>
        LGA,
        /// <summary>
        /// 
        /// </summary>
        StateProvinceRegion,
        /// <summary>
        /// 
        /// </summary>
        DateOfSurvey,
        /// <summary>
        /// 
        /// </summary>
        Scale,
        /// <summary>
        /// 
        /// </summary>
        dbTextSize,
        /// <summary>
        /// 
        /// </summary>
        beaconIdTextSize,
        /// <summary>
        /// 
        /// </summary>
        coordTextSize,
        /// <summary>
        /// 
        /// </summary>
        PlanNoTextSize,
        /// <summary>
        /// 
        /// </summary>
        SurNameTextSize,
        /// <summary>
        /// 
        /// </summary>
        DateTextSize,
        /// <summary>
        /// 
        /// </summary>
        TitleTextSize,
        /// <summary>
        /// 
        /// </summary>
        TitleBuddyTextSize,
        /// <summary>
        /// 
        /// </summary>
        PointStyle,
        /// <summary>
        /// 
        /// </summary>
        OrientTextSize,
        /// <summary>
        /// 
        /// </summary>
        ScaleTextSize,
        /// <summary>
        /// 
        /// </summary>
        BlockPlotTextSize,
        /// <summary>
        /// 
        /// </summary>
        GridIntervalY,
        /// <summary>
        /// 
        /// </summary>
        GridIntervalX,
        /// <summary>
        /// 
        /// </summary>
        ShowArea,
        /// <summary>
        /// 
        /// </summary>
        ShowAreaList,
        /// <summary>
        /// 
        /// </summary>
        AreaListingTextSize,
        /// <summary>
        /// 
        /// </summary>
        AreaTextSize,
        /// <summary>
        /// 
        /// </summary>
        OrPlanItemsTextSize,
        /// <summary>
        /// 
        /// </summary>
        RefPlanNo,
        /// <summary>
        /// 
        /// </summary>
        Designation,
        /// <summary>
        /// 
        /// </summary>
        DistanceUnit,
        /// <summary>
        /// 
        /// </summary>
        CoordinatesOrigin,
        /// <summary>
        /// 
        /// </summary>
        SurveyorsAddress,
        /// <summary>
        /// 
        /// </summary>
        VergePlot,
        /// <summary>
        /// 
        /// </summary>
        VergeGap,

        /// <summary>
        /// Font to display dxt texts
        /// </summary>
        txtFont,
        /// <summary>
        /// notes to print on plan
        /// </summary>
        NotesOnPlan
    }
    /// <summary>
    /// Structure for AutoCad Header initialization
    /// </summary>
    public struct AutoCadHeader
    {
        /// <summary>
        /// Structure for AutoCad Header initialization
        /// </summary>
        public int pointShape;
        /// <summary>
        /// AutoCad version of AutoCad Header structure
        /// </summary>
        public int ACadVsersion;
        /// <summary>
        /// pointsize of AutoCad Header structure
        /// </summary>
        public double pointSize;
        /// <summary>
        /// 
        /// </summary>
        public bool bDraw3D;

        /// <summary>
        /// ininializes Structure for AutoCad Header with 
        /// values of pointShape, version number and pointsize
        /// </summary>
        public AutoCadHeader(int pShape, int acadVersion, double pSize, bool b3D = true)
        {
            pointShape = pShape;
            ACadVsersion = acadVersion;
            pointSize = pSize;
            bDraw3D = b3D;
        }
    }

    /// <summary>
    /// 
    /// </summary>
    public class Program
    {
        /// <summary>
        /// 
        /// </summary>
        public Program()
        {
        }
        public double Area(object table, int FroRow, int ToRow)
        {
            try
            {
                // computes area of tabular coordinates
                // from FroRow to ToRow
                // x-coordinate column eastings and northings
                // y-coordinate column ycol

                DataTable grid = (DataTable)table;
                double area, a1, a2;
                if (grid.Rows[ToRow]["Easting"].ToString() == "")
                    return .0;
                if (grid.Rows[FroRow]["Northing"].ToString() == "")
                    return 0.0;
                if (grid.Rows[ToRow]["Northing"].ToString() == "")
                    return 0.0;
                if (grid.Rows[FroRow]["Easting"].ToString() == "")
                    return 0.0;

                a1 = Convert.ToDouble(grid.Rows[ToRow]["Easting"].ToString()) * Convert.ToDouble(grid.Rows[FroRow]["Northing"].ToString());
                a2 = Convert.ToDouble(grid.Rows[ToRow]["Northing"].ToString()) * Convert.ToDouble(grid.Rows[FroRow]["Easting"].ToString());
                area = (a1 - a2) / 2.0;
                for (int j = FroRow; j < ToRow; j++)
                {
                    a1 = Convert.ToDouble(grid.Rows[j]["Easting"].ToString()) * Convert.ToDouble(grid.Rows[j + 1]["Northing"].ToString());
                    a2 = Convert.ToDouble(grid.Rows[j]["Northing"].ToString()) * Convert.ToDouble(grid.Rows[j + 1]["Easting"].ToString());
                    area += (a1 - a2) / 2.0;
                }
                return Math.Abs(area);

            }
            catch
            {
                String st = "Computation error, zero(0.0) returned! Press\n Retry OK To continue";
                DialogResult result = MessageBox.Show(st, "WRITING AUTOCAD DXF FILE", MessageBoxButtons.OK);
                return 0.0;
            }
        }

        private double GetTextRotation(double degree)
        {
            if (degree >= 270.0 && degree > 360.0)
                return degree - 90.0;
            else if (degree >= 0 && degree > 90.0)
                return 270.0 - degree;
            else if (degree >= 90.0 && degree > 180.0)
                return degree - 90.0;
            else if (degree >= 180 && degree > 270)
                return degree + 90.0;
            return degree;
      }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="inputArray"></param>
        /// <param name="key"></param>
        /// <returns></returns>
        public static bool BinSearch(List<string> inputArray, string key)
        {
            if (inputArray.Count == 0)
                return false;

            int min = 0;
            int max = inputArray.Count - 1;
            while (min <= max)
            {
                int mid = (min + max) / 2;

                if (key == inputArray[mid].ToString())
                {
                    return true;
                }
                else if (string.CompareOrdinal(key, inputArray[mid].ToString()) < 0)
                {
                    max = mid - 1;
                }
                else
                {
                    min = mid + 1;
                }
            }
            return false;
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
            catch/*(IOException ex)*/
            {
                String st = "The file" + filePath + " may be in use by another open application! Press\n Retry Button To open another file\n Or Arbort Button to stop writing dxf file\n Or Ignore Button (if you can close the file) to continue";
                DialogResult result = MessageBox.Show(st, "WRITING AUTOCAD DXF FILE", MessageBoxButtons.AbortRetryIgnore);
                if (result == DialogResult.Abort)
                {
                    return DialogResult.Abort;
                }
                else if (result == DialogResult.Ignore)
                {
                    return DialogResult.Ignore;
                }
                else if (result == DialogResult.Retry)
                {
                    return DialogResult.Retry;
                }

                return DialogResult.Ignore;
            }
        }
        // <param name="ACPL">list of initial values</param>
        /// <summary>
        /// 
        /// <param name="dataIable">datatable instance</param>
        /// <param name="iStartRow">start row of datatable</param>
        /// <param name="iEndRow">end row of datatable</param>
        /// <param name="ah">autoCad header structure instance initializer</param>
        /// <param name="notes">Notes on Survey Plan</param>
        /// <param name="CusPaper"></param>
        /// <param name="objectList">list of initial values</param>
        /// </summary>
        public void WriteAutoCadDXF(ref DataTable dataIable, ref int iStartRow, ref int iEndRow, ref Dictionary<string, object> objectList, ref AutoCadHeader ah, ref ArrayList notes, bool CusPaper= false )
        {
            #region Variables
            // Dictionary Part
            string m_DistanceUnit = objectList["DistanceUnit"].ToString();
            string m_CoordinatesOrigin = objectList["CoordinatesOrigin"].ToString();
            string m_RefPlanNo = objectList["RefPlanNo"].ToString();
            string m_PlanNo = objectList["PlanNo"].ToString();
            string m_SurName = objectList["SurName"].ToString();
            string m_TitleOfSurvey = objectList["TitleOfSurvey"].ToString();
            string m_Locality = objectList["Locality"].ToString();
            string m_LGA = objectList["LGA"].ToString();
            string m_Spr = objectList["StateProvinceRegion"].ToString();
            string m_DateOfSurvey = objectList["DateOfSurvey"].ToString();
            int m_Scale = Convert.ToInt32(objectList["Scale"].ToString());
            double m_dbTextSize = (m_Scale / 500) * Convert.ToDouble(objectList["dbTextSize"].ToString());
            double m_beaconIdTextSize = (m_Scale / 500) * Convert.ToDouble(objectList["beaconIdTextSize"].ToString());
            double m_coordTextSize = (m_Scale / 500) * Convert.ToDouble(objectList["coordTextSize"].ToString());
            double m_PlanNoTextSize = (m_Scale / 500) * Convert.ToDouble(objectList["PlanNoTextSize"].ToString());
            double m_SurNameTextSize = (m_Scale / 500) * Convert.ToDouble(objectList["SurNameTextSize"].ToString());
            double m_DateTextSize = (m_Scale / 500) * Convert.ToDouble(objectList["DateTextSize"].ToString());
            double m_TitleTextSize = (m_Scale / 500) * Convert.ToDouble(objectList["TitleTextSize"].ToString());
            double m_TitleBuddyTextSize = (m_Scale / 500) * Convert.ToDouble(objectList["TitleBuddyTextSize"].ToString());
            double m_PointStyle = Convert.ToDouble(objectList["PointStyle"].ToString());
            double m_OrientTextSize = (m_Scale / 500) * Convert.ToDouble(objectList["OrientTextSize"].ToString());
            double m_ScaleTextSize = (m_Scale / 500) * Convert.ToDouble(objectList["ScaleTextSize"].ToString());
            double m_AreaListingTextSize = (m_Scale / 500) * Convert.ToDouble(objectList["AreaListingTextSize"].ToString());
            double m_AreaTextSize = (m_Scale / 500) * Convert.ToDouble(objectList["AreaTextSize"].ToString());
            double m_OrPlanItemsTextSize = (m_Scale / 500) * Convert.ToDouble(objectList["OrPlanItemsTextSize"].ToString());
            double m_BlockPlotTextSize = (m_Scale / 500) * Convert.ToDouble(objectList["BlockPlotTextSize"].ToString());
            double m_BorderGap = Convert.ToDouble(objectList["BorderGap"].ToString());
            double m_GridIntervalX = Convert.ToDouble(objectList["GridIntervalX"].ToString());
            double m_GridIntervalY = Convert.ToDouble(objectList["GridIntervalY"].ToString());
            int tShowArea = Convert.ToUInt16(objectList["ShowArea"].ToString());
            bool m_ShowAreaWithinPlots = Convert.ToBoolean(tShowArea);
            tShowArea = Convert.ToUInt16(objectList["ShowAreaList"].ToString());
            bool m_ShowAreaList = Convert.ToBoolean(tShowArea);
            string LinearUnit = objectList["DistanceUnit"].ToString();
            string SurveyorsAddress = objectList["SurveyorsAdd"].ToString();
            int iVergePlot = Convert.ToUInt16(objectList["VergePlot"].ToString());
            bool m_bVergePlot = Convert.ToBoolean(iVergePlot);
            double m_vergeGap = Convert.ToDouble(objectList["textBoxVergeGap"].ToString());
   //         short vergeolorIndex = 1;
            string DxfTxtFont = objectList["textFont"].ToString();
            int iFlag = Convert.ToUInt16(objectList["DrawRed"]);
            bool bDrawRed = Convert.ToBoolean(iFlag);
            iFlag = Convert.ToUInt16(objectList["DrawImage"]);
            bool bDrawImage = Convert.ToBoolean(iFlag);
            iFlag = Convert.ToUInt16(objectList["DrawProvisionalText"]);
            bool bDrawProvisionalText = Convert.ToBoolean(iFlag);
            int ListDivisions = Convert.ToInt32(objectList["ListDivisons"].ToString());
            string OutputFolder = objectList["OutputFolder"].ToString();
            iFlag = Convert.ToUInt16(objectList["PerBlockListing"]);
            bool PerBlockListing = Convert.ToBoolean(iFlag);
            string PhoneNumber = objectList["PhoneNo"].ToString();
            string RegNo = objectList["RegistrationNo"] .ToString();
            int  BluePaper = Convert.ToUInt16(objectList["BluePaperPrinting"]);
            bool bBluePaperPrinting = Convert.ToBoolean(BluePaper);

            #endregion Public Variables

            #region OpeningFile

            OpenFileDialog openFileDialog1 = new OpenFileDialog
            {
                InitialDirectory = "c:\\",
                Filter = "Data Exchange Format Files (*.dxf)|*.dxf|All Files (*.*)|*.*",
                FilterIndex = 1,
                RestoreDirectory = true,
                Title = "Opening DXF File",
                FileName = OutputFolder + "Output.dxf",
                ShowHelp = true,
                CheckFileExists = false,
                AddExtension = true
            };

            String myDXFFile = "";
            OpenFile:
            if (openFileDialog1.ShowDialog() == DialogResult.OK)
            {
                  myDXFFile = openFileDialog1.FileName;
             //   myDXFFile = OutputFolder + openFileDialog1.SafeFileName;
            }
            else
            {
                return;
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

            if (File.Exists(myDXFFile))
            {
                String Txt = "Press Yes to Overwrite(Old contents will be deleted!) and No to select another file";
                if (MessageBox.Show(Txt, myDXFFile + "Exists!", MessageBoxButtons.YesNo, MessageBoxIcon.Information) == DialogResult.No)
                    goto OpenFile; ;
                File.Delete(myDXFFile);
            }

            #endregion

            #region Declarations
            List<string> PointhasBnPlotted = new List<string>();
            List<string> LinehasBnPlotted = new List<string>();

            HeaderVariables header = new HeaderVariables
            {
                //      PdMode = (PointShape)ah.pointShape,
                PdMode = PointShape.SquareDot,
                PdSize = ah.pointSize,
                AcadVer = (DxfVersion)ah.ACadVsersion,
                AUprec = 6,
                AUnits = AngleUnitType.DegreesMinutesSeconds,
                LUnits = LinearUnitType.Decimal,
                LUprec = 2,
                InsUnits = DrawingUnits.Meters,

            };
            int nDims = 0;
            ArrayList TabularDimensionArray = new ArrayList
            {
                "{\\LBearing And Distances for Small Lengths}\\PS\\N\t FroPointID\tBearing\tDistance\tToPointID"
            };

            bool bDrawIn3D = ah.bDraw3D;
            DxfDocument mydxf = new DxfDocument(header);
            // xc,yc store all polygon xs,yc
            // 
            List<double> xc = new List<double>();
            List<double> yc = new List<double>();


            String str;
            // These variables get the dimensions of the boundary grid
            double minX = 0.0, minY = 0.0, maxX = 0.0, maxY = 0.0;
// these variables strictly for property
            double MINX = 0.0, MINY = 0.0, MAXX = 0.0, MAXY = 0.0;
            // X, Y gets the total of the eastings and northings for each polygon
            double X = 0.0, Y = 0.0;
            // stores the total no. of points in a polygon
            float nPts = 0.0F;
            double pointGridX = 0.0;
            double pointGridY = 0.0;
            double x1, y1, z1, x2, y2, z2;
            String fPoint, pointId, distance;
            String strArea, block, plot, nameblock;
            Geometrical geom = new Geometrical();
            ArrayList plotList = new ArrayList();
            ArrayList blockList = new ArrayList();
            ArrayList areaList = new ArrayList();
            ArrayList BlockString = new ArrayList();
            ArrayList NameString = new ArrayList();
            List<Vector3> vertexes = null;
            bool bmaxmin = true;
            bool bpointGrid = true;
            bool btagPoint = false;
            bool btagLine = false;
            bool btagging = false;
            string[] tag = { "", "", "" };
            string tag0 = "", tag1 = "", tagString = "";
            int rs = iStartRow;//iEndRow;
            int arearowstart = 0;
            // Declare variables for DataColumn and DataRow objects.
            DataRow row, nextrow, xyRow = null;
            string txtString = "";
            string moreTagString = "";

            CreateDXFFile createdxf = new CreateDXFFile
            {
                dxfTxtFont = DxfTxtFont,
                RecordCopy = bDrawRed,
                BluePaper = bBluePaperPrinting,
                VergedPlot = m_bVergePlot,
                linearUnit = LinearUnit
            };
            createdxf.DxfBegin(mydxf);

            #endregion
            bool bEndOfPlot = false;
            try
            {

                #region Plotting
                while (rs < iEndRow - 1)
                {
                    pickPoint:
                    row = dataIable.Rows[rs];
                    fPoint = row["PointID"].ToString();
                    string WF = "";
                   // int checkrs = rs;

                   // while ((string.IsNullOrEmpty(fPoint)) || (fPoint == "PointID"))
                    if(bEndOfPlot)
                    {
                        row = dataIable.Rows[rs];
                        fPoint = row["PointID"].ToString();
                        bEndOfPlot = false;
                       // rs++;
                    }

                    //if (checkrs > rs)
                    //    rs--;

                    xyRow = dataIable.Rows[rs];
                    str = xyRow["Northing"].ToString();
                    y1 = String.IsNullOrEmpty(str) ? 0.0 : Convert.ToDouble(str);
                    str = xyRow["Easting"].ToString();
                    x1 = String.IsNullOrEmpty(str) ? 0.0 : Convert.ToDouble(str);
                    pointGridX = x1;
                    pointGridY = y1;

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
                        WF = row["TagComments"].ToString();

                        xc.Add(x1);
                        yc.Add(y1);
                        // check for tagging;
                        if (!string.IsNullOrEmpty(row["TagComments"].ToString()))
                        {
                            tagString = row["TagComments"].ToString();
                            tag = tagString.Split('_');
                            if (tag[1] == "Wall Fence")
                            {
                                WF = "WF";
                                tagString = "";
                            }

                            if (tag[0].ToUpper() == "VERGE")
                            {
                                tag0 = tag[0];
                                tag1 = tag[1];

                            }

                        }
                        btagPoint = false;
                        btagLine = false;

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

                        if (!tagString.Equals(""))
                        {
                            tag = tagString.Split('_');
                            tagString = tag[1];
                            btagPoint = tag[0] == "*Point";
                            btagLine = tag[0] == "*Line";
                            btagging = btagLine || btagPoint;
                        }

                        if (!btagging)
                        {
                            X += x1;
                            Y += y1;
                            nPts++;
                        }
                        else
                        {
                            if (tag[1] == "Wall Fence")
                            {
                                //     WF = "WF";
                                btagPoint = false;
                                btagLine = false;
                                goto NotApplicable;// tagging not applicable to Wall Fence
                            }
                            double tagsize = 0.8;
                            if (btagPoint)
                            {

                                switch (tagString)// drawing points tagged ep, sc
                                {
                                    case "Electric Pole":
                                        {
                                            txtString = "EP";
                                            break;

                                        }
                                    case "Public Space":
                                        {
                                            txtString = "PU";
                                            break;

                                        }
                                    case "Survey Beacon":
                                        {
                                            txtString = row["PointID"].ToString();

                                            break;
                                        }
                                    case "Hut":
                                    case "SettleMent":
                                    case "Mosque":
                                    case "School":
                                        {
                                            txtString = row["PointID"].ToString();
                                            break;

                                        }

                                    default:
                                        {
                                            txtString = "UN";// Unknown
                                                             //     createdxf.DrawTaggedPoint(x1, y1, tagsize, 90, txtString, mydxf, LAYERSTYPE.layer_PointFeturesLayer);
                                                             //      break;
                                            break;

                                        }
                                }
                                createdxf.DrawTaggedPoint(x1, y1, tagsize, 90, txtString, mydxf, LAYERSTYPE.layer_PointFeturesLayer);
                            }
                            else if (btagLine)// drawing lines tagged as Road, Drain, etc
                            {
                                vertexes = new List<Vector3>();

                                while (tagString != moreTagString)
                                {
                                    vertexes.Add(new Vector3(x1, y1, z1));

                                    rs++;
                                    row = dataIable.Rows[rs];

                                    str = row["Height"].ToString();
                                    z1 = String.IsNullOrEmpty(str) ? 0.0 : Convert.ToDouble(str);
                                    str = row["Northing"].ToString();
                                    y1 = String.IsNullOrEmpty(str) ? 0.0 : Convert.ToDouble(str);
                                    str = row["Easting"].ToString();
                                    x1 = String.IsNullOrEmpty(str) ? 0.0 : Convert.ToDouble(str);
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

                                    if (row["TagComments"].ToString() != "")
                                    {

                                        tag = row["TagComments"].ToString().Split('_');
                                        moreTagString = tag[1];
                                    }
                                    else
                                    {

                                        moreTagString = "";
                                    }
                                }

                                rs++;// adjust for loop excess or extra read
                                switch (tagString)
                                {
                                    case "Proposed Road":
                                        {
                                            txtString = "PROPOSED ROAD";

                                            createdxf.DrawPRoad(ref vertexes, tagsize, 90, txtString, mydxf, LAYERSTYPE.layer_PointFeturesLayer);
                                            break;
                                        }
                                    case "Existing Road":
                                        {
                                            txtString = "EXISTING ROAD";
                                            createdxf.DrawPRoad(ref vertexes, tagsize, 90, txtString, mydxf, LAYERSTYPE.layer_PointFeturesLayer);
                                        }
                                        break;
                                    case "NRoad":
                                        {
                                            txtString = tag[1];
                                            createdxf.DrawPRoad(ref vertexes, tagsize, 90, txtString, mydxf, LAYERSTYPE.layer_PointFeturesLayer);
                                            break;

                                        }
                                    case "Express Road":
                                        {
                                            txtString = tag[1];
                                            createdxf.DrawExRoad(ref vertexes, tagsize, 90, txtString, mydxf, LAYERSTYPE.layer_ExpressRoads);
                                            break;
                                        }
                                    case "Concrete Drain":
                                        {
                                            txtString = "cd";
                                            createdxf.DrawPolyLine(ref vertexes, tagsize, 90, txtString, mydxf, LAYERSTYPE.layer_Drainages);
                                            break;

                                        }
                                    case "WProposed Road":
                                        {
                                            txtString = "PROPOSED ROAD";
                                            createdxf.DrawTextOnPolyLine(ref vertexes, tagsize, 90, txtString, mydxf, LAYERSTYPE.layer_ProposedRoads);
                                            break;

                                        }
                                    case "WExisting Road":
                                        {
                                            txtString = "EXISTING ROAD";
                                            createdxf.DrawTextOnPolyLine(ref vertexes, tagsize, 90, txtString, mydxf, LAYERSTYPE.layer_ExistingRoads);
                                            break;

                                        }
                                    case "NRoadW":
                                        {
                                            txtString = tag[1];
                                            createdxf.DrawTextOnPolyLine(ref vertexes, tagsize, 90, txtString, mydxf, LAYERSTYPE.layer_ExistingRoads);
                                            break;

                                        }
                                    case "WExpress Road":
                                        {
                                            txtString = tag[1];
                                            createdxf.DrawTextOnPolyLine(ref vertexes, tagsize, 90, txtString, mydxf, LAYERSTYPE.layer_ExpressRoads);
                                            break;

                                        }
                                    case "Connection":
                                        {
                                            double scale = 1;
                                            createdxf.DrawConnectionLines(ref vertexes, m_dbTextSize, mydxf, m_DistanceUnit, LAYERSTYPE.layer_connection, true, scale);
                                            break;
                                        }
                                    case "WConcrete Drain":
                                        {
                                            txtString = "cd";
                                            createdxf.DrawTextOnPolyLine(ref vertexes, tagsize, 90, txtString, mydxf, LAYERSTYPE.layer_Drainages);
                                            break;

                                        }
                                    case "Foot Path":
                                        {
                                            createdxf.DrawPath(ref vertexes, tagsize, 90, "", mydxf, LAYERSTYPE.layer_PathLayers);
                                            break;

                                        }
                                }
                            }
                            btagPoint = false;
                            btagLine = false;
                            btagging = false;
                            tagString = "";
                            moreTagString = "";
                            vertexes.Clear();
                            goto pickPoint; // continue;
                        }
                        NotApplicable:
                        string thisline =  row["PointID"].ToString() + nextrow["PointID"].ToString();
                        string thislineagain = nextrow["PointID"].ToString() + row["PointID"].ToString();

                        str = nextrow["Height"].ToString();
                        z2 = String.IsNullOrEmpty(str) ? 0.0 : Convert.ToDouble(str);
                        str = nextrow["Northing"].ToString();
                        y2 = String.IsNullOrEmpty(str) ? 0.0 : Convert.ToDouble(str);
                        str = nextrow["Easting"].ToString();
                        x2 = String.IsNullOrEmpty(str) ? 0.0 : Convert.ToDouble(str);


                        double Rotdir = geom.BearingFromXY(x1, y1, x2, y2);
                        angle dms = new angle(geom.BearingFromXY(x1, y1, x2, y2));
                        double WCSLength = geom.DistanceFromXY(x1, y1, x2, y2);
                        angle rot = new angle(geom.AntiClockwiseAngleFromXY(x1, y1, x2, y2));
                        distance = string.Format("{0:F3}" + LinearUnit, WCSLength);
                        bool avail = false;
                        //LinehasBnPlotted.Sort();
                  //      if(LinehasBnPlotted.BinarySearch(thisline) != 0 || LinehasBnPlotted.BinarySearch(thislineagain) != 0)
                        #region Commented
                        
                        foreach(string sy in LinehasBnPlotted)
                            {
                                if(thisline == sy)
                                {
                                    avail = true;

                                    break;
                                }

                                if (thislineagain == sy)
                                {
                                    avail = true;
                                    break;
                                }
                            }

                        
                        #endregion
                        if (!avail/*!BinSearch(LinehasBnPlotted, thisline) || !BinSearch(LinehasBnPlotted, thislineagain)*/)
                        {
                            avail = true;
                            Vector3 p1 = new Vector3(x1, y1, z1);
                            Vector3 p2 = new Vector3(x2, y2, z2);
                            if (bDrawIn3D)
                                createdxf.DrawLine3D(p1, p2, mydxf, LAYERSTYPE.layer_boundaryLine);
                            else
                                createdxf.DrawLine(x1, y1, x2, y2, mydxf, LAYERSTYPE.layer_boundaryLine);


                            String bds = dms.Rtodms(dms.radianValue);// bearing
                            bool bTextLength;


                            bTextLength = WCSLength < 10.0;
                            ArrayList br = new ArrayList();
                            bds += WF == "WF" ? " (WF)" : "";
                            br.Add(bds);
                            br.Add(distance);

                            if (bTextLength)
                            {
                                nDims++;
                                bds = nDims.ToString();// change to serial
                                int igg = row["PointID"].ToString().Length;
                                string gg = row["PointID"].ToString();
                                for (int i = igg; i < 10; i++)// to pad row{"PointID"] to at least 5 chars
                                    gg += " ";
                                string be = bDrawRed ? "{\\C256;" + dms.Rtodms(dms.radianValue) + "}" : dms.Rtodms(dms.radianValue);
                                string ds = bDrawRed ? "{\\C256;" + distance + "}" : distance;
                                TabularDimensionArray.Add(bds + "\t" + gg + "\t" + be + "\t" + ds + "\t" + nextrow["PointID"]);
                                createdxf.DrawText((x1 + x2) / 2.0, (y1 + y2) / 2.0, m_dbTextSize, dms.Degrees, bds, mydxf, LAYERSTYPE.layer_bearingsDistances);
                            }
                            else
                            {
                                createdxf.DrawDimensionbd(x1, y1, x2, y2, m_dbTextSize, mydxf, LAYERSTYPE.layer_bearingsDistances);
                                //createdxf.DrawDimensionbdV3(new Line(new Vector2(x1, y1), new Vector2(x2, y2)), m_dbTextSize, mydxf, LAYERSTYPE.layer_bearingsDistances);
                                //createdxf.DrawBlockMText((x1 + x2) / 2.0, (y1 + y2) / 2.0, m_dbTextSize, rot.Degrees, br, mydxf, LAYERSTYPE.layer_bearingsDistances);
                            }

                            LinehasBnPlotted.Add(thisline);
                        }

                        #region comm;
                        
                        avail = false;
                        foreach (string pt in PointhasBnPlotted)
                        {
                            if (pointId == pt)
                            {
                                avail = true;
                                break;
                            }

                        }
                        /**/
                        #endregion
                       // PointhasBnPlotted.Sort();

                        if (!avail/*BinSearch(PointhasBnPlotted, pointId)*/)
                        {

                            avail = true;
                            if (bDrawIn3D)
                                createdxf.DrawPoint3D(x1, y1, z1, mydxf, LAYERSTYPE.layer_PointMarker);
                            else
                                createdxf.DrawPoint(x1, y1, mydxf, LAYERSTYPE.layer_PointMarker);
                            createdxf.DrawText(x1 - 1.0, y1 - 1.0, m_beaconIdTextSize, rot.degreeValue, pointId, mydxf, LAYERSTYPE.layer_beaconId);


                            PointhasBnPlotted.Add(pointId);
                        }

                        rs++;// = rs + 1;
                        if (rs > iEndRow - 1)
                            break;
                     //   row = dataIable.Rows[rs];
                        pointId = nextrow["PointID"].ToString();

                        if(fPoint == pointId)
                        {
                            bEndOfPlot = true;
                        }
                    } while (fPoint != pointId);// end doloop

                    #region Area Calculation)
                    {// for every plot write
                        plot = block = strArea = nameblock = "";
                        for (int r = arearowstart; r <= rs; r++)
                        {

                            DataRow row1 = dataIable.Rows[r];
                            if (row1["NotesAndComments"].ToString().Contains("Plot"))
                            {
                                plot = row1["NotesAndComments"].ToString();
                                plot.Trim();
                                break;
                            }

                        }

                        for (int r = arearowstart; r <= rs; r++)
                        {

                            DataRow row1 = dataIable.Rows[r];
                            if (row1["NotesAndComments"].ToString().Contains("Block"))
                            {
                                block = row1["NotesAndComments"].ToString();
                                block.Trim();
                                break;

                            }

                        }
                        bool noArea = true;
                        for (int r = arearowstart; r <= rs; r++)
                        {

                            DataRow row1 = dataIable.Rows[r];
                            if (row1["NotesAndComments"].ToString().Contains("Area"))
                            {
                                strArea = row1["NotesAndComments"].ToString();
                                strArea.Trim();
                                noArea = true;
                                break;

                            }

                        }
                        if (noArea)
                            strArea = Area(dataIable, arearowstart, rs).ToString();
                       for(int r = arearowstart; r <= rs; r++)
                        {
                            DataRow row1 = dataIable.Rows[r];
                            if (!string.IsNullOrWhiteSpace(row1["TitleCol"].ToString()))
                            {
                                nameblock = row1["TitleCol"].ToString();
                                nameblock.Trim();
                                break;

                            }

                        }

                        createdxf.DrawText(X / nPts, Y / nPts - 1, m_BlockPlotTextSize, 0.0, block, mydxf, LAYERSTYPE.layer_plotIdsInsidePlots);
                        createdxf.DrawText(X / nPts, Y / nPts - 3, m_BlockPlotTextSize, 0.0, plot, mydxf, LAYERSTYPE.layer_plotIdsInsidePlots);
                        if (m_ShowAreaWithinPlots)
                        {
                            createdxf.DrawText(X / nPts, Y / nPts - 5, m_BlockPlotTextSize, 0.0, strArea, mydxf, LAYERSTYPE.layer_AreaInsidePlots);
                        }

                        plotList.Add(plot); blockList.Add(block); areaList.Add(strArea); NameString.Add(nameblock);

                        switch (tag1.ToUpper())
                        {
                            case "RED":
                                createdxf.colorOveride = AciColor.Red;
                                break;
                            case "BLUE":
                                createdxf.colorOveride = AciColor.Blue;
                                break;
                            case "YELLO":
                                createdxf.colorOveride = AciColor.Yellow;
                                break;
                            case "GREEN":
                                createdxf.colorOveride = AciColor.Green;
                                break;
                            case "BLACK":
                                createdxf.colorOveride = AciColor.Magenta;
                                break;
                            case "ORANGE":
                                createdxf.colorOveride = AciColor.Cyan;
                                break;

                                //default:
                                //createdxf.colorOveride = AciColor.Red;

                        }
                        createdxf.DrawVerged(xc, yc, X / nPts, Y / nPts, m_vergeGap, mydxf, LAYERSTYPE.layer_Verging);
                       
                    //    vergeolorIndex++;
                     //   if (vergeolorIndex > 7)
                     //       vergeolorIndex = 1;
                    }
                    #endregion

                    rs++;
                }// end whileloop
                #endregion
            }

            catch (IOException ex)
            {
                Console.WriteLine("Likely Data Entry Error Occured, processing stopped: '{0}'", ex);
                return;
            }

            // (fPoint == "****Pause****")// Arbitrary stop destination
            //breakToEnd:
            MINX = minX;
            MAXX = maxX;
            MINY = minY;
            MAXY = maxY;

            #region Scaling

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
            if(CusPaper)
            {
                UserPaperSize ups = new UserPaperSize(size.Width, size.Height);
                if(ups.ShowDialog() == DialogResult.OK)
                {
                    size.Width = size.Width >= ups.pwidth ? ups.pwidth : size.Width;
                    size.Height = size.Height >= ups.pheight ? ups.pheight : size.Height;

                }

            }
            double gapx = size.Width * m_Scale / 1000.0;// drawing unit
            double gapy = size.Height * m_Scale / 1000.0;
            maxY = maxY + m_GridIntervalY;
            minY = minY - m_GridIntervalY;
            maxX = maxX + m_GridIntervalX;//float(ps.m_StandardSize);
            minX = minX - m_GridIntervalX;//float(ps.m_StandardSize);
                                          // centre plotting along east-west

            int nSpacesX = (int)((maxX - minX) / m_GridIntervalX + 0.5);
            int nSpacesY = (int)((maxY - minY) / m_GridIntervalY + 0.5);
            maxY = minY + nSpacesY * m_GridIntervalY;
            maxX = minX + nSpacesX * m_GridIntervalX;
            #endregion

            #region BorderGridLines

            float bG = (float)(m_BorderGap + ps.m_StandardSize);

            createdxf.DXFGridLines(minX, minY, maxX, maxY, m_DistanceUnit, m_GridIntervalX, m_GridIntervalY, mydxf, LAYERSTYPE.layer_gridLines);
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
            createdxf.DXFBorder(minX - bG, minY - bG, maxX + bG, maxY + bG, mydxf, LAYERSTYPE.layer_border);
            #endregion BorderGridLines

            #region normal area
            if (!m_ShowAreaWithinPlots)
            {
                BlockString.Clear();
                X = minX + gapx * 0.8;//float(ps.m_StandardSize);//40.0;
                if (bpointGrid)
                    if (Math.Abs(minX - pointGridX) < Math.Abs(maxX - pointGridX))
                        X = pointGridX + gapx * 0.80;

                if (plotList.Count <= 3)
                {
                    for (int i = 0; i < plotList.Count; i++)
                        BlockString.Add(plotList[i].ToString() + " " + areaList[i].ToString());

                    createdxf.DrawBlockMText(X + 10, maxY - 18.0, m_AreaTextSize, 0.0, BlockString, mydxf, LAYERSTYPE.layer_area);
                    str = xyRow["Northing"].ToString();
                    y1 = String.IsNullOrEmpty(str) ? 0.0 : Convert.ToDouble(str);
                    str = xyRow["Easting"].ToString();
                    x1 = String.IsNullOrEmpty(str) ? 0.0 : Convert.ToDouble(str);
                    pointGridX = x1;
                    pointGridY = y1;
                    bpointGrid = createdxf.DrawPointGrid(pointGridX, pointGridY, minX, minY, maxX, maxY, m_DistanceUnit, mydxf, LAYERSTYPE.layer_OItemsLayer);
                }
            }
            #endregion normal area

            #region Area Listing
            bool bBlockIsSame = true;

            if (m_ShowAreaList)
            {
                if (ListDivisions == 0)
                    ListDivisions = 1;

                foreach (string ss in blockList)
                    for( int si = 0; si < blockList.Count; si++ )
                    {
                        if(ss != blockList[si].ToString())
                        {
                            bBlockIsSame = false;
                            goto blockIsDif;
                        }

                    }

                blockIsDif:

                int blockIndex = 0;
                //X = minX - m_BorderGap * 0.8;//float(ps.m_StandardSize);//40.0;
               // Y = maxY - 10.0;
                block = "";

                if (plotList.Count > 3)
                {
                    if(bBlockIsSame)// list together, no choice
                    {
                        BlockString = SameBlockAreaListing(plotList, blockList, NameString, areaList, ListDivisions, bDrawRed);
                        createdxf.DrawBoundMText(minX + 0.01 * m_GridIntervalX, maxY - 3.2 * m_GridIntervalY, m_AreaListingTextSize, 0, BlockString, mydxf, LAYERSTYPE.layer_areaListing, m_Scale);

                    }
                    else
                    {
                        if(PerBlockListing)
                        {
                            PointF ptF = new PointF(Convert.ToSingle(minX + 0.01 * m_GridIntervalX), Convert.ToSingle(maxY - 3.2 * m_GridIntervalY));
                            while ( (BlockString = PerBockAreaListing(ref blockIndex, plotList, blockList, NameString, areaList, bDrawRed)) != null)
                            {
                                ptF = createdxf.DrawBoundMText(ptF.X, ptF.Y, m_AreaListingTextSize, 0, BlockString, mydxf, LAYERSTYPE.layer_areaListing, m_Scale);
                            };
                        }
                        else
                        {
                            BlockString = OnceAreaListing(plotList, blockList, NameString, areaList, ListDivisions, bDrawRed);
                            createdxf.DrawBoundMText(minX + 0.01 * m_GridIntervalX, maxY - 3.2 * m_GridIntervalY, m_AreaListingTextSize, 0, BlockString, mydxf, LAYERSTYPE.layer_areaListing, m_Scale);

                        }
                    }

                }
            }

            #endregion  Area Listing

            char[] chars = { ';', '\\' };

            string s;
            #region titleblock
            //float(ps.m_StandardSize);//40.0;
            X = minX + gapx * 0.8;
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
            {
                string fm = m_bVergePlot ? "{\\C256;\\L" : "{\\L";
                s = m_TitleOfSurvey; s = !string.IsNullOrEmpty(s) ? s : fm + "Kehinde Isijola And Co}";
                BlockString.Add(s);
                s = m_Locality; s = !string.IsNullOrEmpty(s) ? s : "Kehinde Isijola Avenue, Mowe";
                BlockString.Add(s);
                s = m_LGA; s = !string.IsNullOrEmpty(s) ? s : "Obafemi-Owode LGA";
                BlockString.Add(s);
                s = m_Spr; s = !string.IsNullOrEmpty(s) ? s : "Ogun State";
                BlockString.Add(s);
                s = string.Format("{0}{1:F0}", "Scale: 1:", m_Scale);
                BlockString.Add(s);
                //\C256;
                s =  bDrawRed ? "{\\C256;ORIGIN: " + m_CoordinatesOrigin +"}" : "ORIGIN : " + m_CoordinatesOrigin;
                BlockString.Add(s);
                s = "Reference Plan No.: " + m_RefPlanNo;
                BlockString.Add(s);
                createdxf.DrawTitleBlockMText(X, Y, m_TitleTextSize, 0.0, BlockString, mydxf, LAYERSTYPE.layer_titleText);
            }
                #endregion// titleblock

                #region graphic scale
                //float(ps.m_StandardSize) 40.0
                X = minX + gapx * 0.6; ;
                if (bpointGrid)
                    if (Math.Abs(minX - pointGridX) < Math.Abs(maxX - pointGridX))
                        X = pointGridX + gapx * 0.20;

                createdxf.DrawScaleGraphics(X, maxY - 4.0, m_ScaleTextSize, 90.0, m_Scale, mydxf, LAYERSTYPE.layer_Scalegraphics);
                #endregion// graphic scale

                #region north point
                s = "U. N.";

                createdxf.DrawNorthPoint3(minX + 0.5 * m_GridIntervalX, maxY, 0.0, m_GridIntervalX, 2.0, s, mydxf, LAYERSTYPE.layer_orientaion);
                createdxf.DrawNorthPoint2(maxX - 1.0, maxY - 1.0, 6.0, 2.0, s, mydxf, LAYERSTYPE.layer_orientaion);
                #endregion// north point

                #region SurveyorsAddress
                X = minX + gapx * 0.8;//float(ps.m_StandardSize);//40.0;
                if (bpointGrid)
                    if (Math.Abs(minX - pointGridX) < Math.Abs(maxX - pointGridX))
                        X = pointGridX + gapx * 0.20;
                string[] SurAddress = SurveyorsAddress.Split(chars);
                BlockString.Clear();
                foreach (string ss in SurAddress)
                {
                    BlockString.Add(ss);
                }

                createdxf.DrawAddressBlockMText(minX + 15.0, minY + 30.0, m_OrPlanItemsTextSize, 0.0, BlockString, mydxf, LAYERSTYPE.layer_SurveyorsAddress);
                #endregion

                #region surveyor Signature
                BlockString.Clear();
                // plan no, surveyor etc
               // Y = minY + 9.0;
                s = "PLAN NO.";
                BlockString.Add(s);
                s = m_PlanNo; s = !string.IsNullOrEmpty(s) ? s : "OG/0807/2012/54";
                BlockString.Add(s);

                createdxf.DrawBlockMText(minX + 10.0, minY + 9.0, m_PlanNoTextSize, 0.0, BlockString, mydxf, LAYERSTYPE.layer_planNo, false);
                BlockString.Clear();

                s = m_SurName; s = !string.IsNullOrEmpty(s) ? s : "Kehinde O. A. Isijola, FNIS";
                BlockString.Add(s);
                s = "Registered Surveyor"; s = !string.IsNullOrEmpty(s) ? s : "Registered Surveyor";
                BlockString.Add(s);
                s = m_DateOfSurvey; s = !string.IsNullOrEmpty(s) ? s : DateTime.UtcNow.ToLongDateString();
                BlockString.Add(s);
                createdxf.DrawBlockMText(maxX - 30.0, minY + 9.0, m_SurNameTextSize, 0.0, BlockString, mydxf, LAYERSTYPE.layer_signature);
                #endregion// surveyor Signature

                #region ExtraItems
                if (TabularDimensionArray.Count > 1)
                 createdxf.DrawBoundMText(MAXX + 0.01 * m_GridIntervalX, maxY - 1.2 * m_GridIntervalY, m_dbTextSize, 0.0, TabularDimensionArray, mydxf, LAYERSTYPE.layer_bearingsDistances, m_Scale);

                if (bDrawProvisionalText)
                    createdxf.DrawText(minX + 20.0, (minY + maxY) / 2.0, m_dbTextSize / 2.0, 0.0, "PROVISIONAL PLAN", mydxf, LAYERSTYPE.layer_OItemsLayer);
                if (bDrawImage)
                {
                    ;
                }
                if ((notes != null) )
                {
                   if(notes.Count > 0)
                    {
                        Size ts = createdxf.GetTextWidth(m_dbTextSize, notes, DxfTxtFont);
                        double tY = (minY + maxY) / 2.0 - ts.Height * notes.Count;
                        createdxf.DrawBlockMText(minX + 20.0, tY, m_dbTextSize, 0.0, notes, mydxf, LAYERSTYPE.layer_NotesOnPlan, false);

                    }

                }
                #endregion

                createdxf.DxfEnd(mydxf, myDXFFile, (DxfVersion)ah.ACadVsersion);
                blockList.Clear();
                areaList.Clear();
                plotList.Clear();
                BlockString.Clear();
                TabularDimensionArray.Clear();

        }

        private ArrayList PerBockAreaListing(ref int blockIndex, ArrayList plotList, ArrayList blockList, ArrayList NameString, ArrayList areaList, bool bDrawRed = false)
        {

            ArrayList BlockString = new ArrayList();
            string block = blockList[blockIndex].ToString();
            BlockString.Add(blockList[blockIndex].ToString());// adding Block ID

            if (blockIndex >= plotList.Count - 1)
                return null;

            string aa = "";
            do
            {
                aa += (bDrawRed ? "{\\C256;" + NameString[blockIndex].ToString() + ":" + "}" : NameString[blockIndex].ToString()) + ":";
                aa += plotList[blockIndex] + " " + (bDrawRed ? "{\\C256;" + areaList[blockIndex].ToString() + "}" : areaList[blockIndex].ToString());
                BlockString.Add(aa);
                aa = "";
                if (blockIndex == plotList.Count - 1)
                    return BlockString;
                blockIndex++;
            } while (block == blockList[blockIndex].ToString());

            return BlockString;

        }

        private ArrayList OnceAreaListing(ArrayList plotList, ArrayList blockList, ArrayList NameString, ArrayList areaList, int ListDivisions, bool bDrawRed = false)
        {
            int rem, sentinel = plotList.Count / ListDivisions;
            int quo = Math.DivRem(blockList.Count, sentinel, out rem);

            ArrayList BlockString = new ArrayList();
            string block = "";

            int blockIndex = 0;
            do
            {

                if (block != blockList[blockIndex].ToString())
                {
                    block = blockList[blockIndex].ToString();
                    BlockString.Add(block);// adding Block ID

                }
                else if (block == blockList[blockIndex].ToString())
                {
                    string aa = "";
                    int i = 0, j = 0, bi = 0;

                    do
                    {
                        for (i = 0; i < quo; i++)
                        {
                            blockIndex = sentinel * i + j;
                            aa += (bDrawRed ? "{\\C256;" + NameString[blockIndex].ToString() + ":" + "}" : NameString[blockIndex].ToString()) + ":";
                            aa += plotList[blockIndex] + " " + (bDrawRed ? "{\\C256;" + areaList[blockIndex].ToString() + "}" : areaList[blockIndex].ToString());
                            j++;
                        }
                        BlockString.Add(aa);
                        aa = "";
                        if (blockIndex == plotList.Count - 1)
                            break;
                        bi++;
                        j = bi;
                    } while (bi < sentinel);

                    blockIndex++;
                   // if (blockIndex >= plotList.Count - 1)
                    //    return BlockString;

                }
                //return null;
            } while (blockIndex <= plotList.Count - 1);
            return BlockString;
        }

        private ArrayList SameBlockAreaListing(ArrayList plotList, ArrayList blockList, ArrayList NameString, ArrayList areaList, int ListDivisions, bool bDrawRed=false)
        {
            int rem, sentinel = plotList.Count / ListDivisions;
            int quo = Math.DivRem(blockList.Count, sentinel, out rem);
            ArrayList BlockString = new ArrayList();

            BlockString.Clear();
            int blockIndex = 0;

            while (blockIndex < plotList.Count)
            {
      //          if (blockIndex == areaList.Count - 1)
      //              break;

                string aa = "";
                int i = 0, j = 0, bi = 0;

                do
                {
                    for (i = 0; i < quo; i++)
                    {
                        blockIndex = sentinel * i + j;
                        aa += (bDrawRed ? "{\\C256;" + NameString[blockIndex].ToString() + ":" + "}" : NameString[blockIndex].ToString()) + ":";
                        aa += blockList[blockIndex] + " " + plotList[blockIndex] + " " + (bDrawRed ? "{\\C256;" + areaList[blockIndex].ToString() + "}" : areaList[blockIndex].ToString());
                        j++;
                    }
                    BlockString.Add(aa);
                    aa = "";
                    if (blockIndex == plotList.Count - 1)
                        break;
                    bi++;
                    j = bi;
                } while (bi < sentinel);

                blockIndex++;
                if (blockIndex >= plotList.Count - 1)
                    break;

            }
            return BlockString;

        }
    }

    /// <summary>
    /// 
    /// </summary>

    public class CreateDXFFile
    {
        ArrayList mLayers = new ArrayList();
        internal string dxfTxtFont;
        internal bool RecordCopy = false;
        internal bool BluePaper = false;
        internal bool VergedPlot = false;
        internal string linearUnit = "m";
        internal string strUseText = "";
        /// <summary>
        /// 
        /// </summary>
        public AciColor colorOveride = (AciColor)null;
        /// <summary>
        /// Parameter to Override Verge All parameter
        /// </summary>
        public string plotVergeOveride = "";


        /// <summary>
        /// 
        /// </summary>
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
            mLayers.Add("PointFeturesLayer");
            mLayers.Add("SurveyBeaconLayers");
            mLayers.Add("SymbolObjectLayers");//32
            mLayers.Add("PathLayers");//33
            mLayers.Add("NotesOnPlan");
            mLayers.Add("VergingLayer");
            //	mLayers.Add("YetToImplemented8");
            //	mLayers.Add("YetToImplemented9");
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="dxf"></param>
        public void DxfBegin(DxfDocument dxf)
        {


            Layer layer1 = new Layer("0")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W5
            };//1
            dxf.Layers.Add(layer1);

            layer1 = new Layer("Border")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W13
            };//2
            dxf.Layers.Add(layer1);

            layer1 = new Layer("BearingsDistances")
            {

                // Color = RecordCopy ? AciColor.Red : AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W5,
                IsVisible = true,

            };//3;
            if (BluePaper)
                layer1.Color = AciColor.Blue;
            else if (RecordCopy)
                layer1.Color = AciColor.Red;
            else
                layer1.Color = AciColor.Default;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("BoundaryLine")
            {
                Color = RecordCopy ? AciColor.Red : AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W13
            };//4
            dxf.Layers.Add(layer1);

            layer1 = new Layer("ConnectionLines")
            {
                Color = AciColor.Blue,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W13
            };//5
            dxf.Layers.Add(layer1);

            layer1 = new Layer("TitleText")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0,

            };//6
            dxf.Layers.Add(layer1);

            layer1 = new Layer("SurveyorsSignature")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//7
            dxf.Layers.Add(layer1);

            layer1 = new Layer("PlanNumber")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//8
            dxf.Layers.Add(layer1);

            layer1 = new Layer("ExternalDetails")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//9
            dxf.Layers.Add(layer1);

            layer1 = new Layer("GridLines")
            {
                Color = AciColor.Blue,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W5
            };//10
            dxf.Layers.Add(layer1);

            layer1 = new Layer("BeaconID")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//11
            dxf.Layers.Add(layer1);

            layer1 = new Layer("Coordinates")
            {
                Color = RecordCopy ? AciColor.Red : AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//12
            dxf.Layers.Add(layer1);

            layer1 = new Layer("CoordinatesOrigin")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//13
            dxf.Layers.Add(layer1);

            layer1 = new Layer("Area")
            {
                Color = RecordCopy ? AciColor.Red : AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//14
            dxf.Layers.Add(layer1);

            layer1 = new Layer("AreaListing")
            {
                Color = RecordCopy ? AciColor.Red : AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//15
            dxf.Layers.Add(layer1);

            layer1 = new Layer("AreaInsidePlots")
            {
                Color = RecordCopy ? AciColor.Red : AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//16
            dxf.Layers.Add(layer1);

            layer1 = new Layer("PlotIds")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//17
            dxf.Layers.Add(layer1);

            layer1 = new Layer("PlotIdsInsidePlots")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//18
            dxf.Layers.Add(layer1);

            layer1 = new Layer("PointMarker")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//19
            dxf.Layers.Add(layer1);

            layer1 = new Layer("Orientation")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W5
            };//20
            dxf.Layers.Add(layer1);

            layer1 = new Layer("ScaleText")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//21
            dxf.Layers.Add(layer1);

            layer1 = new Layer("ScaleGraphics")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W5
            };//22
            dxf.Layers.Add(layer1);

            layer1 = new Layer("RefPlanNo")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//23
            dxf.Layers.Add(layer1);

            layer1 = new Layer("SurveyorsName")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//24
            dxf.Layers.Add(layer1);

            layer1 = new Layer("SurveyorsAddress")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//25
            dxf.Layers.Add(layer1);

            layer1 = new Layer("ExistingRoads")
            {
                Color = AciColor.Default,
                Linetype = Linetype.DashDot,
                Lineweight = Lineweight.W0
            };//26
            dxf.Layers.Add(layer1);

            layer1 = new Layer("ProposedRoads")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W13
            };//27
            dxf.Layers.Add(layer1);

            layer1 = new Layer("ExpressRoads")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W15
            };//28
            dxf.Layers.Add(layer1);

            layer1 = new Layer("OtherRoads")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W15
            };//29
            dxf.Layers.Add(layer1);

            layer1 = new Layer("Drainages")
            {
                Color = AciColor.Default,
                Linetype = Linetype.DashDot,
                Lineweight = Lineweight.W5
            };//30
            dxf.Layers.Add(layer1);

            layer1 = new Layer("OtherItems")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//31
            dxf.Layers.Add(layer1);


            layer1 = new Layer("SurveyBeaconLayers")
            {
                Color = AciColor.Default,
                Lineweight = Lineweight.W0
            };//32
            dxf.Layers.Add(layer1);

            layer1 = new Layer("SymbolObjectLayers")
            {
                Color = AciColor.Default,
                Lineweight = Lineweight.W0
            };//33
            dxf.Layers.Add(layer1);

            layer1 = new Layer("PathLayers")
            {
                Color = AciColor.Default,
                Lineweight = Lineweight.W5,
                Linetype = Linetype.Dashed
            };//34
            dxf.Layers.Add(layer1);

            layer1 = new Layer("NotesOnPlan")
            {
                Color = RecordCopy ? AciColor.Blue : AciColor.Default,
                Lineweight = Lineweight.W5,
                Linetype = Linetype.Continuous

            };//35
            dxf.Layers.Add(layer1);

            layer1 = new Layer("VergingLayer")
            {
                Color = colorOveride == (AciColor)null ? AciColor.Red : colorOveride,
                Lineweight = Lineweight.W13,
                Linetype = Linetype.Continuous

            };//36
            dxf.Layers.Add(layer1);

            dxf.Layouts.Add(new Layout("Layout1"));

        }

        /// <summary>
        /// 
        /// </summary>
        /// <param name="dxf"></param>
        public void DxfResetLayers(DxfDocument dxf)
        {

            dxf.Layers.Clear();

            Layer layer1 = new Layer("0")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W5
            };//1
            dxf.Layers.Add(layer1);

            layer1 = new Layer("Border")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W13
            };//2
            dxf.Layers.Add(layer1);

            layer1 = new Layer("BearingsDistances")
            {

                // Color = RecordCopy ? AciColor.Red : AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W5,
                IsVisible = true,

            };//3;
            if (BluePaper)
                layer1.Color = AciColor.Blue;
            else if (RecordCopy)
                layer1.Color = AciColor.Red;
            else
                layer1.Color = AciColor.Default;
            dxf.Layers.Add(layer1);

            layer1 = new Layer("BoundaryLine")
            {
                Color = RecordCopy ? AciColor.Red : AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W13
            };//4
            dxf.Layers.Add(layer1);

            layer1 = new Layer("ConnectionLines")
            {
                Color = AciColor.Blue,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W13
            };//5
            dxf.Layers.Add(layer1);

            layer1 = new Layer("TitleText")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0,

            };//6
            dxf.Layers.Add(layer1);

            layer1 = new Layer("SurveyorsSignature")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//7
            dxf.Layers.Add(layer1);

            layer1 = new Layer("PlanNumber")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//8
            dxf.Layers.Add(layer1);

            layer1 = new Layer("ExternalDetails")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//9
            dxf.Layers.Add(layer1);

            layer1 = new Layer("GridLines")
            {
                Color = AciColor.Blue,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W5
            };//10
            dxf.Layers.Add(layer1);

            layer1 = new Layer("BeaconID")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//11
            dxf.Layers.Add(layer1);

            layer1 = new Layer("Coordinates")
            {
                Color = RecordCopy ? AciColor.Red : AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//12
            dxf.Layers.Add(layer1);

            layer1 = new Layer("CoordinatesOrigin")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//13
            dxf.Layers.Add(layer1);

            layer1 = new Layer("Area")
            {
                Color = RecordCopy ? AciColor.Red : AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//14
            dxf.Layers.Add(layer1);

            layer1 = new Layer("AreaListing")
            {
                Color = RecordCopy ? AciColor.Red : AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//15
            dxf.Layers.Add(layer1);

            layer1 = new Layer("AreaInsidePlots")
            {
                Color = RecordCopy ? AciColor.Red : AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//16
            dxf.Layers.Add(layer1);

            layer1 = new Layer("PlotIds")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//17
            dxf.Layers.Add(layer1);

            layer1 = new Layer("PlotIdsInsidePlots")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//18
            dxf.Layers.Add(layer1);

            layer1 = new Layer("PointMarker")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//19
            dxf.Layers.Add(layer1);

            layer1 = new Layer("Orientation")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W5
            };//20
            dxf.Layers.Add(layer1);

            layer1 = new Layer("ScaleText")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//21
            dxf.Layers.Add(layer1);

            layer1 = new Layer("ScaleGraphics")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W5
            };//22
            dxf.Layers.Add(layer1);

            layer1 = new Layer("RefPlanNo")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//23
            dxf.Layers.Add(layer1);

            layer1 = new Layer("SurveyorsName")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//24
            dxf.Layers.Add(layer1);

            layer1 = new Layer("SurveyorsAddress")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//25
            dxf.Layers.Add(layer1);

            layer1 = new Layer("ExistingRoads")
            {
                Color = AciColor.Default,
                Linetype = Linetype.DashDot,
                Lineweight = Lineweight.W0
            };//26
            dxf.Layers.Add(layer1);

            layer1 = new Layer("ProposedRoads")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W13
            };//27
            dxf.Layers.Add(layer1);

            layer1 = new Layer("ExpressRoads")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W15
            };//28
            dxf.Layers.Add(layer1);

            layer1 = new Layer("OtherRoads")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W15
            };//29
            dxf.Layers.Add(layer1);

            layer1 = new Layer("Drainages")
            {
                Color = AciColor.Default,
                Linetype = Linetype.DashDot,
                Lineweight = Lineweight.W5
            };//30
            dxf.Layers.Add(layer1);

            layer1 = new Layer("OtherItems")
            {
                Color = AciColor.Default,
                Linetype = Linetype.Continuous,
                Lineweight = Lineweight.W0
            };//31
            dxf.Layers.Add(layer1);


            layer1 = new Layer("SurveyBeaconLayers")
            {
                Color = AciColor.Default,
                Lineweight = Lineweight.W0
            };//32
            dxf.Layers.Add(layer1);

            layer1 = new Layer("SymbolObjectLayers")
            {
                Color = AciColor.Default,
                Lineweight = Lineweight.W0
            };//33
            dxf.Layers.Add(layer1);

            layer1 = new Layer("PathLayers")
            {
                Color = AciColor.Default,
                Lineweight = Lineweight.W5,
                Linetype = Linetype.Dashed
            };//34
            dxf.Layers.Add(layer1);

            layer1 = new Layer("NotesOnPlan")
            {
                Color = RecordCopy ? AciColor.Blue : AciColor.Default,
                Lineweight = Lineweight.W5,
                Linetype = Linetype.Continuous

            };//35
            dxf.Layers.Add(layer1);

            layer1 = new Layer("VergingLayer")
            {
                Color = colorOveride == (AciColor)null ? AciColor.Red : colorOveride,
                Lineweight = Lineweight.W13,
                Linetype = Linetype.Continuous

            };//36
            dxf.Layers.Add(layer1);

            dxf.Layouts.Add(new Layout("Layout1"));

        }

        /// <summary>
        /// 
        /// </summary>
        /// <param name="dxf"></param>
        /// <param name="dxfFile"></param>
        /// <param name="AutoCadVersion"></param>
        public void DxfEnd(DxfDocument dxf, string dxfFile, DxfVersion AutoCadVersion)
        {
            dxf.DrawingVariables.AcadVer = AutoCadVersion;// DxfVersion.AutoCad2010;
            dxf.Save(dxfFile);
            String Txt = AutoCadVersion.ToString() + Environment.NewLine + "File saved as " + dxfFile + Environment.NewLine;
            Txt += "Read using " + AutoCadVersion.ToString() + " Or Higher Version." + Environment.NewLine + "You may need the menu:" + Environment.NewLine;
            Txt += "View->Zoom->Extents to bring the drawing into view";
             MessageBox.Show(Txt);
        }

        /// <summary>
        /// 
        /// </summary>
        /// <param name="x">x-coordinate of point</param>
        /// <param name="y">y-coordinate of point</param>
        /// <param name="dxf">DxfDocument object</param>
        /// <param name="layer">layer is layer property of point</param>
        public void DrawPoint(double x, double y, DxfDocument dxf, LAYERSTYPE layer)
        {

            // write all entities in model space:
            Point point = new Point(new Vector2(x, y))
            {
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                Color = AciColor.ByLayer
            };
            dxf.AddEntity(point);
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="z"></param>
        /// <param name="dxf"></param>
        /// <param name="layer"></param>
        public void DrawPoint3D(double x, double y, double z, DxfDocument dxf, LAYERSTYPE layer)
        {
            Point point = new Point(new Vector3(x, y, z))
            {
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                Color = AciColor.ByLayer
            };
            dxf.AddEntity(point);

        }

        /// <summary>
        /// 
        /// </summary>
        /// <param name="x1">starting x-coordinate of pointx</param>
        /// <param name="y1">starting y-coordinate of point</param>
        /// <param name="x2">ending x-coordinate of point</param>
        /// <param name="y2">ending y-coordinate of point</param>
        /// <param name="dxf">Dxf Document Object</param>
        /// <param name="layer">Layer object</param>
        /// <param name="scale">line scale</param>
        public void DrawLine(double x1, double y1, double x2, double y2, DxfDocument dxf, LAYERSTYPE layer, double scale = 1)
        {
            Vector2 p1 = new Vector2(x1, y1);
            Vector2 p2 = new Vector2(x2, y2);
            Line line = new Line(p1, p2)
            {
                Color = AciColor.ByLayer,
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                Linetype = Linetype.ByLayer,
                Lineweight = Lineweight.ByLayer,
                LinetypeScale = scale
            };
            dxf.AddEntity(line);
        }
        /// <summary>
        /// DRaws 3D line
        /// </summary>
        /// <param name="p1"></param>
        /// <param name="p2"></param>
        /// <param name="dxf"></param>
        /// <param name="layer"></param>
        /// <param name="scale">scale of line</param>
        public void DrawLine3D(Vector3 p1, Vector3 p2, DxfDocument dxf, LAYERSTYPE layer, double scale = 1)
        {
            Line line = new Line(p1, p2)
            {
                Color = AciColor.ByLayer,
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                Lineweight = Lineweight.ByLayer, // 1.0 mm
                LinetypeScale = scale
            };
            dxf.AddEntity(line);

        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x1">starting x-coordinate of text rectangle</param>
        /// <param name="y1">starting y-coordinate of text rectangle</param>
        /// <param name="x2">ending x-coordinate of text rectangle</param>
        /// <param name="y2">ending y-coordinate of text rectangle</param>
        /// <param name="th">height of text object</param>
        /// <param name="dxf">Dxf Document Object</param>
        /// <param name="layer">Layer object</param>
        public void DrawDimensionbd(double x1, double y1, double x2, double y2, double th, DxfDocument dxf, LAYERSTYPE layer)
        {
             Geometrical geom = new Geometrical();
             angle dms = new angle(geom.BearingFromXY(x1, y1, x2, y2));
             double WCSLength = geom.DistanceFromXY(x1, y1, x2, y2);
             string distance = string.Format("{0:F3}" + linearUnit, WCSLength);
            strUseText = dms.Result + "\\X" + distance;
            //bool ns = dms.Degrees > 95 || dms.Degrees < 180;
            //bool sn = dms.Degrees > 135 || dms.Degrees < 170;

            Vector2 p1 = new Vector2(x1, y1);
            Vector2 p2 = new Vector2(x2, y2);

            AlignedDimension dim = new AlignedDimension(p1, p2, 10)
            {
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                Color = AciColor.ByLayer,
                UserText = strUseText,
                LineSpacingFactor = 2,
                Lineweight = Lineweight.ByLayer,
                TextRotation = dms.Degrees - 90,// dms.Degrees > 95 || dms.Degrees < 180
                TextReferencePoint = new Vector2((x1 + x2)/2.0, (y1 + y2)/2.0),
          
            };
          //  dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.ArrowSize, style.ArrowSize * 5.0));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.ExtLine1Off, true));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.ExtLine2Off, true));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DimLine1Off, true));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DimLine2Off, true));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DimArrow1, null));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DimArrow2, DimensionArrowhead.Box));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DimAngularUnits, AngleUnitType.DecimalDegrees));

            dxf.AddEntity(dim);
        }

        /// <summary>
        /// 
        /// </summary>
        /// <param name="line">reference line of dimension</param>
        /// <param name="th">height of text object</param>
        /// <param name="dxf">Dxf Document Object</param>
        /// <param name="layer">Layer object</param>
        public void DrawDimensionbdV3(Line line, double th, DxfDocument dxf, LAYERSTYPE layer)
        {
            Geometrical geom = new Geometrical();
            angle dms = new angle(geom.BearingFromXY(line.StartPoint.X, line.StartPoint.Y, line.EndPoint.X, line.EndPoint.Y));
            double WCSLength = geom.DistanceFromXY(line.StartPoint.X, line.StartPoint.Y, line.EndPoint.X, line.EndPoint.Y);
            string distance = string.Format("{0:F3}" + linearUnit, WCSLength);
            strUseText = dms.Result + "\\X" + distance;

            DimensionStyle style = new DimensionStyle("MyStyle")
            {
                DimArrow1 = DimensionArrowhead.None,
                DimArrow2 = DimensionArrowhead.BoxFilled,
                TextStyle = new TextStyle(dxfTxtFont),
                DimLine1Off = true,
                DimLine2Off = true,
                ExtLine1Off = true,
                ExtLine2Off = true,
                TextHorizontalPlacement = DimensionStyleTextHorizontalPlacement.Centered,
                TextHeight = th,
                TextOffset = 0.0,
                TextVerticalPlacement = DimensionStyleTextVerticalPlacement.Above

            };


            AlignedDimension dim = new AlignedDimension(line, 2.0, style)
            {
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                Color = AciColor.ByLayer,
                UserText = strUseText,
                LineSpacingFactor = 1.0,
                Lineweight = Lineweight.ByLayer,
                TextRotation = dms.Degrees - 90,
               // TextReferencePoint = new Vector2((line.StartPoint.X + line.EndPoint.X) / 2.0, (line.StartPoint.Y + line.EndPoint.Y) / 2.0),

            };
            //  dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.ArrowSize, style.ArrowSize * 5.0));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.ExtLine1Off, true));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.ExtLine2Off, true));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DimLine1Off, true));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DimLine2Off, true));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DimArrow1, null));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DimArrow2, DimensionArrowhead.Box));
            dim.StyleOverrides.Add(new DimensionStyleOverride(DimensionStyleOverrideType.DimAngularUnits, AngleUnitType.DecimalDegrees));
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
       /// <param name="layer"></param>
        public void DrawSolid(double x1, double y1, double x2, double y2, DxfDocument dxf, LAYERSTYPE layer)
        {

            Solid solid = new Solid
            {
                //       solid.Layer.Name = mLayers[(int)layer].ToString();
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                Color = AciColor.ByLayer,
                Lineweight = Lineweight.ByLayer,
                Linetype = Linetype.ByLayer,
                FirstVertex = new Vector2(x1, y1),
                SecondVertex = new Vector2(x2, y1),
                ThirdVertex = new Vector2(x1, y2),
                FourthVertex = new Vector2(x2, y2)
            };
            dxf.AddEntity(solid);
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="radius"></param>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="dxf"></param>
        /// <param name="layer"></param>
        public void DrawCircle(double radius, double x, double y, DxfDocument dxf, LAYERSTYPE layer)
        {
            Vector2 p1 = new Vector2(x, y);
            Circle circle = new Circle(p1, radius)
            {
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                Linetype = Linetype.ByLayer,
                Lineweight = Lineweight.ByLayer,
                Color = AciColor.ByLayer
            };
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
        /// <param name="layer"></param>
        public void DrawText(double x, double y, double th, double rot, string text, DxfDocument dxf, LAYERSTYPE layer)
        {
            Text texts = new Text(text, new Vector2(x, y), 0.8)
            {
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                Rotation = rot,
                Height = th,
                Value = text,
                Color = AciColor.ByLayer,
                Lineweight = Lineweight.ByLayer,
                Linetype = Linetype.ByLayer,
                Alignment = TextAlignment.Aligned,


            };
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
        /// <param name="layer"></param>
        /// <returns></returns>
        public int DXFGridLines(double x1, double y1, double x2, double y2, string du, double GridX, double GridY, DxfDocument dxf, LAYERSTYPE layer)
        {

            int nSpacesX = (int)((x2 - x1) / GridX + 0.5);
            int nSpacesY = (int)((y2 - y1) / GridY + 0.5);
            double y3 = y1 + GridY * nSpacesY;
            double x3 = x1 + GridX * nSpacesX;
            x3 = x3 > x2 ? x2 : x3;
            y3 = y3 > y2 ? y2 : y3;

            DrawLine(x1, y1, x1, y3, dxf, layer);
            DrawLine(x1, y3, x3, y3, dxf, layer);
            DrawLine(x3, y3, x3, y1, dxf, layer);
            DrawLine(x1, y1, x3, y1, dxf, layer);
            double x31, y31;

            for (int i = 1; i <= nSpacesY; i++)
            {
                double nn = (double)i;
                y31 = y1 + (GridY * nn);
                y31 = y31 > y2 ? y2 : y31;
                DrawLine(x1, y31, x3, y31, dxf, layer);
            }

            for (int i = 1; i <= nSpacesX; i++)
            {
                double nn = (double)i;
                x31 = x1 + (GridX * nn);
                x31 = x31 > x2 ? x2 : x31;
                DrawLine(x31, y1, x31, y3, dxf, layer);
            }

            double size = 2.0;
            string Title5;
            for (int i = 0; i <= nSpacesY; i++)
            {
                double nn = (double)i;
                y31 = y1 + (GridY * nn);
                y31 = y31 > y2 ? y2 : y31;
                Title5 = string.Format("{0:F0}" + du + "N", y31);
                DrawText(x1 - 11.0, y31, size, 0.0, Title5, dxf, layer);// right
                DrawText(x3, y31, size, 0.0, Title5, dxf, layer);// left
            }

            for (int i = 0; i <= nSpacesX; i++)
            {
                double nn = (double)i;
                x31 = x1 + (GridX * nn);
                x31 = x31 > x2 ? x2 : x31;
                Title5 = string.Format("{0:F0}" + du + "E", x31);
                DrawText(x31, y3 - 1.0, size, -90.0, Title5, dxf, layer);// up
                DrawText(x31, y1 + 2.5, size, 90.0, Title5, dxf, layer);// down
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
        /// <param name="layer"></param>
        /// <returns></returns>
        public bool DrawPointGrid(double x, double y, double minX, double minY, double maxX, double maxY, string du, DxfDocument dxf, LAYERSTYPE layer)
        {

            DrawLine(x, y, minX, y, dxf, layer);
            DrawLine(x, y, maxX, y, dxf, layer);
            DrawLine(x, y, x, minY, dxf, layer);
            DrawLine(x, y, x, maxY, dxf, layer);

            double size = 2.0;
            string Title5;
            Title5 = string.Format("{0:F3}" + du + "N", y);
            DrawText(maxX - 16.0, y + 0.5, size, 0.0, Title5, dxf, layer);

            Title5 = string.Format("{0:F3}" + du + "E", x);
            DrawText(x - 0.5, minY + 1.0, size, 90.0, Title5, dxf, layer);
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
        /// <param name="layer"></param>
        /// <returns> true or false</returns>
        public bool DrawNorthPoint(double x, double y, double maxY, double th, string np, DxfDocument dxf, LAYERSTYPE layer)
        {

            DrawLine(x, maxY, x - 4.0, maxY - 4.0, dxf, layer);
            DrawLine(x - 4.0, maxY - 4.0, x + 8.0, maxY - 4.0, dxf, layer);
            DrawText(x + 1.0, maxY - 4, th, 0.0, np, dxf, layer);

            return true;
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="z"></param>
        /// <param name="dg"></param>
        /// <param name="th"></param>
        /// <param name="np"></param>
        /// <param name="dxf"></param>
        /// <param name="layer"></param>
        /// <returns>true or false</returns>
        public bool DrawNorthPoint3(double x, double y, double z, double dg, double th, string np, DxfDocument dxf, LAYERSTYPE layer)
        {
            List<Vector3> vertices = new List<Vector3>();
            double x1, y1, xc, yc, x5, y5, x7, y7, xt, yt;
            vertices.Add(new Vector3(x, y, z));//p1 
            xt = x;
            yt = y - dg;

            // double brg = Math.PI - Math.PI / 6.0;
            x1 = x + 0.25 * dg;// dg * Math.Cos(brg);
            y1 = y - dg;// + dg * Math.Sin(brg);
            vertices.Add(new Vector3(x1, y1, z));//p2 at 150degrees
                                                    //brg = Math.PI + Math.PI / 6.0;
            x1 = x - 0.25 * dg;// + dg * Math.Cos(brg);
                                // y1 = y + dg * Math.Sin(brg);
            vertices.Add(new Vector3(x1, y1, z));//p3 at 210 degrees

            vertices.Add(new Vector3(x, y, z));//p1 again to colose triangle
            x1 = x;// + 2.0 * dg * Math.Cos(Math.PI);
            y1 = y - 2.0 * dg;// + 2.0 * dg * Math.Sin(Math.PI);
            vertices.Add(new Vector3(x1, y1, z));//p4

            Polyline poly = new Polyline(vertices)
            {
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                Color = AciColor.ByLayer,
                Linetype = Linetype.ByLayer,
                Lineweight = Lineweight.ByLayer
            };
            dxf.AddEntity(poly);

            xc = x;// + 0.5 * dg * Math.Cos(Math.PI);
            yc = y - 0.5 * dg;// + 0.5 * dg * Math.Sin(Math.PI);
            x5 = xc - 0.5 * dg;// + 0.5 * dg * Math.Cos(0.75 * Math.PI);
            y5 = yc;// + 0.5 * dg * Math.Sin(0.75 * Math.PI);
            x7 = xc + 0.5 * dg;// * Math.Cos(0.5 * Math.PI);
            y7 = yc;// + 0.5 * dg * Math.Sin(0.5 * Math.PI);

            DrawLine(x5, y5, x7, y7, dxf, layer);
            Ellipse ellipse = new Ellipse(new Vector3(xc, yc, 0), 0.5 * dg, 0.3 * dg)
            {
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                Color = AciColor.ByLayer,
                Linetype = Linetype.ByLayer,
                Lineweight = Lineweight.ByLayer
            };
            dxf.AddEntity(ellipse);
            Circle circle = new Circle(new Vector3(xc, yc, 0), 0.05 * dg)
            {
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                Color = AciColor.ByLayer,
                Linetype = Linetype.ByLayer,
                Lineweight = Lineweight.ByLayer

            };
            dxf.AddEntity(circle);
            DrawLine(x5, y5, x7, y7, dxf, layer);
            DrawText(xc + 3.0, yc + 0.5, th, 0.0, np, dxf, layer);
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
        /// <param name="layer"></param>
        /// <returns></returns>
        public bool DrawNorthPoint2(double x, double y, double rad, double th, string np, DxfDocument dxf, LAYERSTYPE layer)
        {
            double XT = x - 2.0;
            double YT = y - 2.0;

            DrawCircle(rad, x, y, dxf, layer);
            DrawText(XT + 1.0, YT, th, 0.0, np, dxf, layer);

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
        /// <param name="layer"></param>
        /// <returns></returns>
        public int DXFBorder(double x1, double y1, double x2, double y2, DxfDocument dxf, LAYERSTYPE layer)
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

            DrawLine(x1, y1, x1, y2, dxf, layer);
            DrawLine(x1, y2, x2, y2, dxf, layer);
            DrawLine(x2, y2, x2, y1, dxf, layer);
            DrawLine(x1, y1, x2, y1, dxf, layer);

            string Title1 = "AutoCad Plotting Of TogoGraphicxGIS Output ";
            double size = 1.20;
            DrawText(x1, y2 + 23, size, 0.0, Title1, dxf, layer);
            string Title2 = "CopyRight: Kehinde O. A. Isijola, 2015";
            double yDelta = y1 - 30;
            DrawText(x1, y2 + 18, size, 0.0, Title2, dxf, layer);
            string dateCreate = DateTime.UtcNow.ToLongDateString();
            DrawText(x1, y2 + 13, size, 0.0, dateCreate, dxf, layer);
            string Title4 = "Eastings";
            size = 2.0;
            DrawText(x1 + 6, y2 - 5.0, size, 0.0, Title4, dxf, layer);
            string Title7 = " Northings";
            DrawText(x1 + 1, y2 - 3.0, size, -90.0, Title7, dxf, layer);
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
        /// <param name="layer"></param>
        public void DrawMText(double x, double y, double th, double rot, string text, DxfDocument dxf, LAYERSTYPE layer)
        {

            TextStyle style = new TextStyle(dxfTxtFont);
            Vector2 p1 = new Vector2(x, y);
            int txtWidth = GetTextWidth(th, text, dxfTxtFont);
            MText texts = new MText(p1, th, txtWidth, style)
            {
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                Value = text,
                Height = th,
                Rotation = rot,
                Color = AciColor.ByLayer
            };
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
        /// <param name="layer"></param>
        public void DrawTitleBlockMText(double x, double y, double th, double rot, ArrayList textArray, DxfDocument dxf, LAYERSTYPE layer)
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
            //          dxfTxtFont = "Times.ttf";
            TextStyle style = new TextStyle("Arial.ttf");

            Size size = GetTextWidth(th, textArray, dxfTxtFont);
            MText mText = new MText(new Vector2(x, y), th, size.Width, style)
            {
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                Rotation = rot,
                LineSpacingFactor = 1.0,
                //ParagraphHeightFactor = 1.0,
                Color = AciColor.ByLayer,
                Linetype = Linetype.ByLayer,
                Lineweight = Lineweight.ByLayer,
                AttachmentPoint = MTextAttachmentPoint.TopCenter
            };

            //    MTextFormattingOptions options = new MTextFormattingOptions(mText.Style);
            //mText.AttachmentPoint = MTextAttachmentPoint.TopCenter;

            //  options.Underline = true;
            for (int i = 0; i < textArray.Count; i++)
            {
                if (i == 2)
                {
                    //      options.Bold = true;
                    mText.Height = 1.5;
                }
                else
                {
                    //      options.Bold = false;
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
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="th"></param>
        /// <param name="rot"></param>
        /// <param name="textArray"></param>
        /// <param name="dxf"></param>
        /// <param name="layer"></param>
        public void DrawAddressBlockMText(double x, double y, double th, double rot, ArrayList textArray, DxfDocument dxf, LAYERSTYPE layer)
        {

            TextStyle style = new TextStyle(dxfTxtFont);
            Vector2 p1 = new Vector2(x, y);
            Size size = GetTextWidth(th, textArray, dxfTxtFont);

            MText mText = new MText(p1, th, size.Width, style)
            {
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                Rotation = rot,
                Linetype = Linetype.ByLayer,
                Lineweight = Lineweight.ByLayer,
                Color = AciColor.ByLayer,
                AttachmentPoint = MTextAttachmentPoint.TopCenter
            };
            //   MTextFormattingOptions options = new MTextFormattingOptions(mText.Style);
            //mText.AttachmentPoint = MTextAttachmentPoint.TopCenter;

            for (int i = 0; i < textArray.Count; i++)
            {
                mText.Write(textArray[i].ToString());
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
        /// <param name="layer"></param>
        /// <param name="centre"></param>
        public void DrawBlockMText(double x, double y, double th, double rot, ArrayList textArray, DxfDocument dxf, LAYERSTYPE layer, bool centre = true)
        {
            TextStyle style = new TextStyle(dxfTxtFont);
            style.ObliqueAngle = 0;
            
            Vector2 p = new Vector2(x, y);

            Size size = GetTextWidth(th, textArray, dxfTxtFont);
            MText mText = new MText(p, th, size.Width, style)
            {
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                Rotation = rot,
                Color = AciColor.ByLayer,
                Lineweight = Lineweight.ByLayer,
                Linetype = Linetype.ByLayer,
                Style = style,
                AttachmentPoint = centre ? MTextAttachmentPoint.MiddleCenter : MTextAttachmentPoint.MiddleLeft,
                    
                    
            };
        //    MTextFormattingOptions options = new MTextFormattingOptions();

            for (int i = 0; i < textArray.Count; i++)
            {
                mText.Write(textArray[i].ToString());
                mText.EndParagraph();
            }
            dxf.AddEntity(mText);
        }
        /// <summary>
        /// Draws multiline text and draws a bounding rectangle round it
        /// </summary>
        /// <param name="x">x position of text</param>
        /// <param name="y">y position of text</param>
        /// <param name="th">height of text</param>
        /// <param name="rot">rotation of text</param>
        /// <param name="textArray">text to draw with bound</param>
        /// <param name="Scale"></param>
        /// <param name="dxf">Dxf Document object</param>
        /// <param name="layer">layer of multiline text</param>
        public PointF DrawBoundMText(double x, double y, double th, double rot, ArrayList textArray, DxfDocument dxf, LAYERSTYPE layer, int Scale)
        {
                TextStyle style = new TextStyle(dxfTxtFont);
                Vector2 p = new Vector2(x, y);

                Size size = GetTextWidth(th, textArray, dxfTxtFont);
                MText mText = new MText(p, th, size.Width, style)
                {
                    Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                    Rotation = rot,
                    Color = AciColor.ByLayer,
                    Lineweight = Lineweight.ByLayer,
                    Linetype = Linetype.ByLayer,
                    Style = style,
                    AttachmentPoint = MTextAttachmentPoint.MiddleCenter,


                };
                MTextFormattingOptions options = new MTextFormattingOptions();
                mText.AttachmentPoint = MTextAttachmentPoint.TopLeft;

                for (int i = 0; i < textArray.Count; i++)
                {
                    mText.Write(textArray[i].ToString());
                    mText.EndParagraph();
                }
                dxf.AddEntity(mText);

            size = GetTextArrayWidth(th, textArray, dxfTxtFont);
            
            // draw bounding rectangle 
            List<Vector3> vectors = new List<Vector3>();
            double x1 = x - 0.5;
            double y1 = y + 1.0;
            double x2 = x1 + size.Width * Scale / 1000.0;
            double y2 = y1 - size.Height * Scale / 1000.0 - 1.0;
            Vector3 p1 = new Vector3(x1, y1, 0.0);// Upper Left
            Vector3 p2 = new Vector3(x2, y1, 0.0);// Upper right
            Vector3 p3 = new Vector3(x2, y2, 0.0);// Lower right
            Vector3 p4 = new Vector3(x1, y2, 0.0);// lower Left
            vectors.Add(p1);// Upper Left
            vectors.Add(p2);// Upper right
            vectors.Add(p3);// Lower Left
            vectors.Add(p4);// right

            DrawLine3D(p1, p2, dxf, layer, Scale);
            DrawLine3D(p2, p3, dxf, layer, Scale);
            DrawLine3D(p3, p4, dxf, layer, Scale);
            DrawLine3D(p4, p1, dxf, layer, Scale);
            float xx = Convert.ToSingle(x2), yy = Convert.ToSingle(y2);
            return new PointF(xx, yy);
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
        /// <param name="layer"></param>

        public void DrawScaleGraphics(double X, double Y, double th, double rot, int Scale, DxfDocument dxf, LAYERSTYPE layer)
        {
            float l = 1.0f;
            DrawLine(X, Y - 21.0, X + 35.0, Y - 21.0, dxf, layer);// draw horizontals
            DrawLine(X, Y - 22, X + 35.0, Y - 22.0, dxf, layer);
            string s;
            bool drawsolid = false;
            double x1 = X, y1 = Y - 21.0, x2 = X, y2 = Y - 22.0;
            for (int i = 0; i <= 8; i++)
            {
                DrawLine(X, Y - 20.5, X, Y - 22.0, dxf, layer);//draw verticals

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

                DrawText(X, Y - 20.0, th, 90.0, s, dxf, layer);
                X = X + l * Scale / 100.0;
                x2 = x1 + l * Scale / 100.0;
                if (drawsolid)
                    DrawSolid(x1, y1, x2, y2, dxf, layer);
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
        /// <param name="layer"></param>
        public void DrawTaggedLines(double x1, double y1, double x2, double y2, double th, double rot, string txtString, DxfDocument dxf, LAYERSTYPE layer)
        {
            DrawLine(x1, y1, x2, y2, dxf, layer);// draw horizontals
            DrawText(x1, y1, th, rot, txtString, dxf, layer);

        }

        /// <summary>
        /// 
        /// </summary>
        /// <param name="vertexes"></param>
        /// <param name="th"></param>
        /// <param name="rot"></param>
        /// <param name="txtString"></param>
        /// <param name="dxf"></param>
        /// <param name="layer"></param>
        public void DrawPolyLine(ref List<Vector3> vertexes, double th, double rot, string txtString, DxfDocument dxf, LAYERSTYPE layer)
        {
            Polyline poly = new Polyline(vertexes)
            {
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                Color = AciColor.ByLayer,
                Linetype = Linetype.ByLayer,
                Lineweight = Lineweight.ByLayer
            };
            dxf.AddEntity(poly);
            DrawText(vertexes[0].X, vertexes[0].Y, th, rot, txtString, dxf, layer);

        }
        /// <summary>
        /// Use to draw rectangle, etc
        /// </summary>
        /// <param name="vertexes"></param>
        /// <param name="dxf"></param>
        /// <param name="layer"></param>

        public void DrawLWPolyLine(ref List<Vector3> vertexes, DxfDocument dxf, LAYERSTYPE layer)
        {
            List<LwPolylineVertex> lp = new List<LwPolylineVertex>();
            // vertexes of the light weight polyline, they are defined in WCS (World Coordinate System)
            foreach (Vector3 vector in vertexes)
            {
                lp.Add(new LwPolylineVertex(vector.X, vector.Y, 0.0));
            }

            LwPolyline lwp = new LwPolyline(lp, true)
            {
                // the normal will define the plane where the lwpolyline is defined
                Normal = new Vector3(1.0, 0.0, 0.0),
                // the entity elevation defines the z vector of the vertexes along the entity normal
                Elevation = 0.0,
                Layer = dxf.Layers[mLayers[(int)layer].ToString()]
            };

            dxf.AddEntity(lwp);

        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="vertexes">corners of poly</param>
        /// <param name="th">height of text</param>
        /// <param name="rot">rotation of text</param>
        /// <param name="txtString">text to write</param>
        /// <param name="dxf">document object</param>
        /// <param name="layer">layer</param>
        public void DrawTextOnPolyLine(ref List<Vector3> vertexes, double th, double rot, string txtString, DxfDocument dxf, LAYERSTYPE layer)
        {
            foreach (Vector3 v3 in vertexes)
            {
                double x = v3.X;
                double y = v3.Y;
                DrawMText(x, y, th, rot, txtString, dxf, layer);
            }

        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="dxf"></param>
        public void DrawToPaperSpace(DxfDocument dxf)
        {
            Layout layout1 = new Layout("PaperSpace");
            dxf.Layouts.Add(layout1);
            dxf.ActiveLayout = "PaperSpace";
            {
                foreach (EntityObject entity in dxf.Layouts.GetReferences(Layout.ModelSpaceName))
                {
                    dxf.ActiveLayout = layout1.Name;
                    dxf.AddEntity((EntityObject)entity.Clone());
                }
            }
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
        /// <param name="layer"></param>
        public void DrawVerged(List<double> xc, List<double> yc, double mX, double mY, double vergeGap, DxfDocument dxf, LAYERSTYPE layer)
        {

          if (RecordCopy || !VergedPlot)
                return;

            double x1, y1, x2, y2;
            double xv1, yv1, xv2, yv2;
            double xm = 0.0, ym = 0.0;
            double xmin = xc[0], ymin = yc[0], xmax = xc[0], ymax = yc[0];
            angle dms1, dms2;
            double d1, d2;
            Geometrical geom = new Geometrical();

            for (int c = 0; c < xc.Count - 1; c++)
            {
                xmin = Math.Min(xmin, xc[c]);
                xmax = Math.Max(xmax, xc[c]);
                ymin = Math.Min(ymin, yc[c]);
                ymax = Math.Max(ymax, yc[c]);
            }
            ym = ymin + (ymax - ymin)/ 2.0;
            xm = xmin + (xmax - xmin)/ 2.0;
            // compute coordintes
            for (int i = 0; i < xc.Count - 1; i++)
            {
                x1 = xc[i];
                y1 = yc[i];
                x2 = xc[i + 1];
                y2 = yc[i + 1];
                dms1 = new angle(geom.BearingFromXY(xm, ym, x1, y1));
                dms2 = new angle(geom.BearingFromXY(xm, ym, x2, y2));
                d1 = geom.DistanceFromXY(xm, ym, x1, y1) - vergeGap;
                d2 = geom.DistanceFromXY(xm, ym, x2, y2) - vergeGap;
                xv1 = xm + d1 * Math.Sin(dms1.radianValue);
                xv2 = xm + d2 * Math.Sin(dms2.radianValue);
                yv1 = ym + d1 * Math.Cos(dms1.radianValue);
                yv2 = ym + d2 * Math.Cos(dms2.radianValue);
                DrawLine(xv1, yv1, xv2, yv2, dxf, layer);
            }

            x1 = xc[0];
            y1 = yc[0];
            x2 = xc[xc.Count - 1];
            y2 = yc[xc.Count - 1];
            dms1 = new angle(geom.BearingFromXY(xm, ym, x1, y1));
            dms2 = new angle(geom.BearingFromXY(xm, ym, x2, y2));
            d1 = geom.DistanceFromXY(xm, ym, x1, y1) - vergeGap;
            d2 = geom.DistanceFromXY(xm, ym, x2, y2) - vergeGap;
            xv1 = xm + d1 * Math.Sin(dms1.radianValue);
            xv2 = xm + d2 * Math.Sin(dms2.radianValue);
            yv1 = ym + d1 * Math.Cos(dms1.radianValue);
            yv2 = ym + d2 * Math.Cos(dms2.radianValue);
            DrawLine(xv1, yv1, xv2, yv2, dxf, layer);
            colorOveride = (AciColor)null;

        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="imageFile"></param>
        /// <param name="x">x position of image</param>
        /// <param name="y">y position of image</param>
        /// <param name="dxf">DxfDocument object</param>
        /// <param name="layer">layer of image</param>

        public void DrawImage(string imageFile, double x, double y, DxfDocument dxf, LAYERSTYPE layer)//jpeg file
        {
            ImageDefinition imageDef = new ImageDefinition(imageFile, "MyImage");
            imageDef.ResolutionUnits = ImageResolutionUnits.Centimeters;
            double width = imageDef.Width / imageDef.HorizontalResolution;
            double height = imageDef.Height / imageDef.VerticalResolution;
            Image image = new Image(imageDef, new Vector2(x, y), width, height)
            {
                Rotation = 30,
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
            };


            // the coordinates of the clipping boundary are relative to the image with its actual dimensions and not to the width and height of its definition.
            // this clipping boundary will only show the middle center of the image.
            double x1 = width / 4;
            double y1 = height / 4;
            ClippingBoundary clip = new ClippingBoundary(x1, y1, 2 * x1, 2 * y1);
            image.ClippingBoundary = clip;

            dxf.AddEntity(image);

        }

        /// <param name="x">x position of image</param>
        /// <param name="y">y position of image</param>
        /// <param name="th">text height</param>
        /// <param name="rot">text rotation</param>
        /// <param name="txtString">string to write</param>
        /// <param name="dxf">DxfDocument object</param>
        /// <param name="layer">layer of image</param>
        public void DrawTaggedPoint(double x, double y, double th, double rot, string txtString, DxfDocument dxf, LAYERSTYPE layer)
        {
            DrawPoint(x, y, dxf, layer);
            DrawText(x, y, th, rot, txtString, dxf, layer);

        }
        /// <summary>
        /// This method draws a map symbol at point(x, y)
        /// Symbol object can be a hut, church, mosque
        /// Symbol will be represented in a polygon
        /// </summary>
        /// <param name="x">Starting point x</param>
        /// <param name="y">Starting point y</param>
        /// <param name="th"></param>
        /// <param name="rot">Rotation angle</param>
        /// <param name="txtString">text string describing symbol</param>
        /// <param name="dxf">dxf object</param>
        /// <param name="layer">symbol layer</param>
        /// <param name="writetxt">Option to write txtString</param>
        public void DrawSymbolObject(double x, double y, double th, double rot, string txtString, DxfDocument dxf, LAYERSTYPE layer, bool writetxt = false)
        {
            List<Point> p = new List<Point>();
            List<double> xx = new List<double>();
            List<double> yy = new List<double>();
            Geometrical geom = new Geometrical();

            switch (txtString)
            {
                case "School":
                    break;
                case "Mosque":
                    break;
                case "Hut":
                case "Settlement":
                    {
                        // compute hut points
                        xx.Add(x); // point 1
                        yy.Add(y); // point 1
                        x = x + 1.4 * Math.Cos(Math.PI / 4.0);
                        y = y + 1.4 * Math.Sin(Math.PI / 4);
                        xx.Add(x); // point 2
                        yy.Add(y); // point 2
                        x = x + 2.0 * Math.Cos(Math.PI);
                        y = y + 2.0 * Math.Sin(Math.PI);
                        xx.Add(x); // point 3
                        yy.Add(y); // point 3
                        x = x + 2.0 * Math.Cos(Math.PI * 1.5);
                        y = y + 2.0 * Math.Sin(Math.PI * 1.5);
                        xx.Add(x); // point 4
                        yy.Add(y); // point 4
                        x = x + 2.0 * Math.Cos(0.0);
                        y = y + 2.0 * Math.Sin(0);
                        xx.Add(x); // point 5
                        yy.Add(y); // point 5
                        DrawLine(xx[0], yy[0], xx[1], yy[1], dxf, layer);// draw up
                        DrawLine(xx[1], yy[1], xx[4], yy[4], dxf, layer);
                        DrawLine(xx[4], yy[4], xx[0], yy[0], dxf, layer);

                        DrawLine(xx[1], yy[1], xx[2], yy[2], dxf, layer);// draw down
                        DrawLine(xx[2], yy[2], xx[3], yy[3], dxf, layer);
                        DrawLine(xx[3], yy[3], xx[4], yy[4], dxf, layer);
                        DrawLine(xx[4], yy[4], xx[1], yy[1], dxf, layer);

                    }
                    break;
                default:
                    break;
            }
            //            Polyline poly = new Polyline(vertexes);
            //            poly.Layer = dxf.Layers[mLayers[(int)layer].ToString()];
            //            dxf.AddEntity(poly);
            if (writetxt)
                DrawText(x + 10, y, th, rot, txtString, dxf, layer);

        }
        /// <summary>
        /// Draws a path eg foot path
        /// </summary>
        /// <param name="vertexes"></param>
        /// <param name="th">text height</param>
        /// <param name="rot">text rotation</param>
        /// <param name="txtString">text to write</param>
        /// <param name="dxf">dxf object</param>
        /// <param name="layer">layer of text</param>
        /// <param name="writetxt">option (true or false) to write text</param>
        /// 
        public void DrawPath(ref List<Vector3> vertexes, double th, double rot, string txtString, DxfDocument dxf, LAYERSTYPE layer, bool writetxt = false)
        {
            Polyline pline = new Polyline(vertexes)
            {
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                Color = AciColor.ByLayer,
                Linetype = Linetype.ByLayer,
                Lineweight = Lineweight.ByLayer

            };
            dxf.AddEntity(pline);
            if (writetxt)
                DrawText(vertexes[0].X + 10.0, vertexes[0].Y, th, rot, txtString, dxf, layer);

        }
        /// <summary>
        /// This method draws connection lines
        /// </summary>
        /// <param name="th">text height</param>
        /// <param name="vertexes">list of point coordinates</param>
        /// <param name="linearUnit">Unit of computed measurement</param>
        /// <param name="dxf">DxfDocument object</param>
        /// <param name="layer">layer of connection lines</param>
        /// <param name="scale">scale of connection lines</param>
        /// <param name="bDrawIn3D">flag to use 2D or 3D</param>

        public void DrawConnectionLines(ref List<Vector3> vertexes, double th, DxfDocument dxf, string linearUnit, LAYERSTYPE layer, bool bDrawIn3D, double scale = 1)
        {
            double x1, y1, x2, y2, z1 = 0.0, z2 = 0.0;
            Geometrical geom = new Geometrical();
            for (int i = 1; i < vertexes.Count; i++)
            {
                x1 = vertexes[i - 1].X;
                y1 = vertexes[i - 1].Y;
                x2 = vertexes[i].X;
                y2 = vertexes[i].Y;
                //double Rotdir = geom.BearingFromXY(x1, y1, x2, y2);
               // angle dms = new angle(geom.BearingFromXY(x1, y1, x2, y2));
                //double WCSLength = geom.DistanceFromXY(x1, y1, x2, y2);
               // angle rot = new angle(geom.AntiClockwiseAngleFromXY(x1, y1, x2, y2));
                //string distance = string.Format("{0:F3}" + linearUnit, WCSLength);

                Vector3 p1 = new Vector3(x1, y1, z1);
                Vector3 p2 = new Vector3(x2, y2, z2);
                if (bDrawIn3D)
                    DrawLine3D(p1, p2, dxf, layer, scale);
                else
                    DrawLine(x1, y1, x2, y2, dxf, layer, scale);


               // string bds = dms.Rtodms(dms.radianValue);// bearing
               // bds += "\\X" + distance;

                DrawDimensionbdV3(new Line(p1, p2), th, dxf, layer);
            }

        }

        /// <summary>
        /// 
        /// </summary>
        /// <param name="th">text height</param>
        /// <param name="vertexes">list of point coordinates</param>
        /// <param name="rot">text rotaion</param>
        /// <param name="dxf">DxfDocument object</param>
        /// <param name="layer">layer of connection lines</param>
        /// <param name="txtString">accompanying string</param>
        /// <param name="writetxt">flag to write accompanying string</param>
        public void DrawERoad(ref List<Vector3> vertexes, double th, double rot, string txtString, DxfDocument dxf, LAYERSTYPE layer, bool writetxt = false)
        {
            List<Vector2> vertexes2 = new List<Vector2>();
            for (int i = 0; i < vertexes.Count; i++)
                vertexes2.Add(new Vector2(vertexes[i].X, vertexes[i].Y));

            MLine mLine = new MLine(vertexes2)
            {
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                Lineweight = Lineweight.ByLayer,
                Linetype = Linetype.ByLayer,
                Color = AciColor.ByLayer,
                Scale = 2
            };
            dxf.AddEntity(mLine);
            if (writetxt)
                DrawText(vertexes[0].X + 10.0, vertexes[0].Y, th, rot, txtString, dxf, layer);

        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="vertexes"></param>
        /// <param name="th"></param>
        /// <param name="rot"></param>
        /// <param name="txtString"></param>
        /// <param name="dxf"></param>
        /// <param name="layer"></param>
        /// <param name="writetxt"></param>
        public void DrawExRoad(ref List<Vector3> vertexes, double th, double rot, string txtString, DxfDocument dxf, LAYERSTYPE layer, bool writetxt = false)
        {
            List<Vector2> vertexes2 = new List<Vector2>();
            for (int i = 0; i < vertexes.Count; i++)
                vertexes2.Add(new Vector2(vertexes[i].X, vertexes[i].Y));
            MLineStyle mLineStyle = new MLineStyle("myStyle");
            // mLineStyle.
            MLine mLine = new MLine(vertexes2)
            {
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                Lineweight = Lineweight.ByLayer,
                Linetype = Linetype.ByLayer,
                Color = AciColor.ByLayer,
                Scale = 4

            };
            dxf.AddEntity(mLine);
            if (writetxt)
                DrawText(vertexes[0].X + 10.0, vertexes[0].Y, th, rot, txtString, dxf, layer);

        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="vertexes"></param>
        /// <param name="th"></param>
        /// <param name="rot"></param>
        /// <param name="txtString"></param>
        /// <param name="dxf"></param>
        /// <param name="layer"></param>
        /// <param name="writetxt"></param>
        public void DrawPRoad(ref List<Vector3> vertexes, double th, double rot, string txtString, DxfDocument dxf, LAYERSTYPE layer, bool writetxt = false)
        {
            List<Vector2> vertexes2 = new List<Vector2>();
            for (int i = 0; i < vertexes.Count; i++)
                vertexes2.Add(new Vector2(vertexes[i].X, vertexes[i].Y));

            MLine mLine = new MLine(vertexes2)
            {
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                Lineweight = Lineweight.ByLayer,
                Linetype = Linetype.ByLayer,
                Color = AciColor.ByLayer,
                Scale = 2
            };
            dxf.AddEntity(mLine);
            if (writetxt)
                DrawText(vertexes[0].X + 10.0, vertexes[0].Y, th, rot, txtString, dxf, layer);

        }
        /// <summary>
        /// Use to draw foliage, bushes, etc
        /// </summary>
        /// <param name="vertexes"></param>
        /// <param name="th"></param>
        /// <param name="rot"></param>
        /// <param name="txtString"></param>
        /// <param name="dxf"></param>
        /// <param name="layer"></param>
        public void DrawSpline(ref List<Vector3> vertexes, double th, double rot, string txtString, DxfDocument dxf, LAYERSTYPE layer)
        {
            Spline spline = new Spline(vertexes)
            {
                Layer = dxf.Layers[mLayers[(int)layer].ToString()],
                StartTangent = vertexes[0],
                Normal = Vector3.UnitZ,
                Color = AciColor.ByLayer

            };

            dxf.AddEntity(spline);
            // DrawText(vertexes[0].X, vertexes[0].Y, th, rot, txtString, dxf, layer);

        }
        /// <summary>
        /// get the width of text
        /// </summary>
        /// <param name="th">text height</param>
        /// <param name="text">the text</param>
        /// <param name="ftStr">font string</param>
        /// <returns></returns>
        public int GetTextWidth(double th, String text, String ftStr)
            {

                Font font = new Font(ftStr, (float)th, GraphicsUnit.Point);
                Size size = TextRenderer.MeasureText(text, font);
                return size.Width;
            }
        /// <summary>
        /// get the width of text
        /// </summary>
        /// <param name="th">text height</param>
        /// <param name="textArray">the text Array to write</param>
        /// <param name="ftStr">font string</param>
        /// <returns></returns>
        public Size GetTextWidth(double th, ArrayList textArray, string ftStr)
            {
            // returns the size, in pixels, of the texts in textArray; 
                int largestindex = 0;
                for (int i = 0; i < textArray.Count - 1; i++)
                    if (textArray[largestindex].ToString().Length < textArray[i].ToString().Length)
                        largestindex = i;

                Font font = new Font(ftStr, (float)th, GraphicsUnit.Point);
                Size size = TextRenderer.MeasureText(textArray[largestindex].ToString(), font);
                size.Height *= textArray.Count;  
                return size;
            }

        /// <summary>
        /// get the width of text
        /// </summary>
        /// <param name="th">text height</param>
        /// <param name="textArray">the text Array to write</param>
        /// <param name="ftStr">font string</param>
        /// <returns></returns>
        public Size GetTextArrayWidth(double th, ArrayList textArray, string ftStr)
        {
            SizeF wsize;
            // returns the size, in mm, of the texts in textArray; 
            int largestindex = 0;
            for (int i = 0; i < textArray.Count; i++)
                if (textArray[largestindex].ToString().Length > textArray[i].ToString().Length)
                    largestindex = i;

            using (Graphics graphics = Graphics.FromImage(new Bitmap(1, 1)))
            {
                float thw = Convert.ToSingle(th * 3.40);
                GraphicsUnit unit = graphics.PageUnit;
                graphics.PageUnit = GraphicsUnit.Millimeter;
                wsize = graphics.MeasureString(textArray[largestindex].ToString(), new Font(ftStr, thw, System.Drawing.FontStyle.Regular, GraphicsUnit.Millimeter));
                wsize.Height *= textArray.Count;
                graphics.PageUnit = unit;
            }
            Size size = new Size((int)wsize.Width, (int)wsize.Height);
            return size;
        }
      
#pragma warning restore IDE0060 // Remove unused parameter

#pragma warning disable IDE0060 // Remove unused parameter

    }


    /// <summary>
    /// 
    /// </summary>
    [Serializable]
    public class PaperSize
    {
        ArrayList m_paperWidths = new ArrayList();
        ArrayList m_paperLengths = new ArrayList();
        /// <summary>
        /// 
        /// </summary>
        public int m_StandardSize;

        /// <summary>
        ///  paper size
        /// </summary>
        /// 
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
        /// <summary>
        ///     returns standard paper size, in appropriate orientation, suitable for the drawing in mm
        ///
        /// </summary>

        public Size GetPaperSize(double drgwidth, double drglength)
        {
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
        /// <summary>
        /// 
        /// </summary>
        [Serializable]
        public class DataEntryException : Exception
        {
            /// <summary>
            /// 
            /// </summary>
            public DataEntryException()
            {
            }
            /// <summary>
            /// 
            /// </summary>
            /// <param name="message"></param>
            public DataEntryException(string message)
                : base(message)
            {
            }
            /// <summary>
            /// 
            /// </summary>
            /// <param name="message"></param>
            /// <param name="inner"></param>
            public DataEntryException(string message, Exception inner)
                : base(message, inner)
            {
            }
        }
    }
}
 