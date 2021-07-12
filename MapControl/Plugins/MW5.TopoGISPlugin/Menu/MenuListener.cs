// --------------------------------------------------------------------------------------------------------------------
// <copyright file="MenuListener.cs" company="MapWindow OSS Team - www.mapwindow.org">
//   MapWindow OSS Team - 2015
// </copyright>
// <summary>
//   The menu listener.
// </summary>
// --------------------------------------------------------------------------------------------------------------------

namespace MW5.TopoGISPlugin
{
    #region

    using System;
    using System.Collections.Generic;
    using System.Linq;
    using System.Text;
    using System.Windows.Forms;
    using System.Drawing;
    using System.Collections;
    using System.IO;
    using System.Data;

    using MW5.Plugins;
    using MW5.Plugins.Enums;
    using MW5.Plugins.Events;
    using MW5.Plugins.Concrete;
    using MW5.Plugins.Interfaces;
    using MW5.Plugins.Services;
    using MW5.Plugins.TopoGISPlugin.Properties;
    using MW5.TopoGISPlugin.Menu;
    using MW5.Api.Concrete;
    using MW5.Api.Interfaces;
    using MW5.Api.Enums;
    using MW5.Api.Map;
    using MW5.Services.Views;
    using MW5.Projections.Forms;
    using MW5.Projections.Helpers;
    #endregion
 
    /// <summary>
    ///     The menu listener.
    /// </summary>
    public class MenuListener
    {
        #region Constants

        /// <summary>
        ///     The key to identify the dock panel
        /// </summary>
        /// <remarks>Change it to fit your plug-in</remarks>
        private const string DOCKPANELKEY = "DockPanel-DF7EB8F3-5D2B-4865-B474-3798E23BBE74";

        #endregion

        #region Fields

        /// <summary>
        ///     The application context.
        /// </summary>
        private readonly IAppContext _context;

        /// <summary>
        ///     The message service.
        /// </summary>
  //      private readonly IMessageService _messageService;

        /// <summary>
        ///     A user control as a sample for a dockable window.
        /// </summary>
        private readonly TopoPluginWindow _topoPluginWindow;
        /// <summary>
        /// The _plugin.
        /// </summary>
        private readonly InitPlugin _plugin;

        private FeatureSet PlotsFeatureSet = new FeatureSet(GeometryType.Polygon);
        int fldIDXY, blockIDp, plotIDp, plotOwnerp, fldAreap;
        int PlotsLayerHandle = -1;
        private FeatureSet PointIDFeatureSet = new FeatureSet(GeometryType.Point);
        int fPID, fldX, fldY;
        int PointIDLayerHandle = -1;
        private FeatureSet AreaFeatureSet = new FeatureSet(GeometryType.Polygon);
        int pID, fldXArea, fldYArea, blockID, plotID,plotOwner, fldArea;
        int AreaLayerHandle;
        private FeatureSet DetailsFeatureSet = new FeatureSet(GeometryType.Polygon);
        int DetailsLayerHandle = -1;
        private FeatureSet BDFeatureSet = new FeatureSet(GeometryType.Polyline);
        private FeatureSet RoadFeatureSet = new FeatureSet(GeometryType.Polyline);


        int BDLayerHandle = -1;
        int RoadLayerHandle = -1;
        string PlotsLayerFile;
        string PointIDLayerFile;
        string DetailsLayerFile;
        string AreaLayerFile;
        string BDLayerFile;
        string RoadLayerFile;

        DataInput di = null;
 //       string feError = "Selected file exists!\n you must select a new file name";

        public ArrayList pointID = new ArrayList();
        public ArrayList bp = new ArrayList();
        public List<double> x = new List<double>();
        public List<double> y = new List<double>();


        string datafilepath = Environment.GetFolderPath(System.Environment.SpecialFolder.MyDocuments) + @"AllTxtFiles.txt";
        string shapefileStub;
        int nStartingPoint = 0;
        int nEndingPoint = 0;
        int nSelectedRows = 0;
        int epsgCode = 0;

        angle an = new angle();
        Geometrical geom = new Geometrical();
        DataTable dataTable = new DataTable();

        #endregion

        #region Constructors and Destructors

        /// <summary>
        /// Initializes a new instance of the <see cref="MenuListener"/> class.
        /// </summary>
        /// <param name="context">
        /// The application context.
        /// </param>
        /// <param name="plugin">
        /// The plugin.
        /// </param>
        /// <param name="messageService">
        /// The message service.
        /// </param>
        /// <param name="sampleDockWindow">
        /// The sample dock wi
        /// </param>
 //       public MenuListener(IAppContext context, InitPlugin plugin, IMessageService messageService, TopoPluginWindow topoPluginWindow)
        public MenuListener(IAppContext context, InitPlugin plugin, TopoPluginWindow topoPluginWindow)
        {
            if (context == null)
            {
                throw new ArgumentNullException("context");
            }

            if (plugin == null)
            {
                throw new ArgumentNullException("plugin");
            }

            if (topoPluginWindow == null)
            {
                throw new ArgumentNullException("topoPluginWindow");
            }
            // Save to local properties:
            _context = context;
       //     _messageService = messageService;
            _topoPluginWindow = topoPluginWindow;
            _plugin = plugin;

            // Create event handlers:
            plugin.ItemClicked += Plugin_ItemClicked;
        }

        #endregion



        #region Methods
        public void Plot()
        {
            CreateShapefiles();
        }
        /// <summary>
        /// Add a dockable window to the panels
        /// </summary>
        private void AddDockWindowToPanels()
        {
            var panels = _context.DockPanels;

            // Check if the panel not already exists:
            var myPanel = panels.Find(DOCKPANELKEY);
            if (myPanel != null)
            {
                myPanel.Visible = true;
                return;
            }

            // Panel is not yet loaded:
            panels.Lock();
            var panel = panels.Add(_topoPluginWindow, DOCKPANELKEY, _plugin.Identity);
            panel.Caption = "TopoGISPlugin dock window";
       //     panel.SetIcon(Resources.ico_topoGISPlugin);
            panel.SetIcon(Resources.ico_template);

            // TODO: Read configuration setting to show the window like the last time:
            var preview = panels.Preview;
            if (preview != null && preview.Visible)
            {
                panel.DockTo(preview, DockPanelState.Tabbed, 150);
            }

            panels.Unlock();

            _topoPluginWindow.Write("AddDockWindowToPanels", "Add to panel");
        }
        internal void CreateShapefiles()
        {
            bool bPutPlotOnSeparateLayer = true;
            bool bPutPointIDOnSeparateLayer = true;
            //   bool bPutAreaOnSeparateLayer = true;
            bool bPutDetailsOnSeparateLayer = false;
            bool bPutBDOnSeparateLayer = true;

            if(di.dataGridView1.SelectedRows.Count == 0)
            {
                if (PlotsFeatureSet.Features.Count > 0)
                {
                    MessageBox.Show("This will result into overlapping plotting, aborted");
                    return;
                }
                nStartingPoint = 0;
                nEndingPoint = di.dataGridView1.Rows.Count;

            }
            else
            { 
                for(int i = 0; i < di.dataGridView1.Rows.Count; i++)
                    if(di.dataGridView1.Rows[i].Selected)
                    {
                        nStartingPoint = i;
                        break;
                    }
            nSelectedRows = di.dataGridView1.SelectedRows.Count;
            nEndingPoint = nStartingPoint + nSelectedRows;
            di.dataGridView1.ClearSelection();
            }

              BDFeatureSet.Projection.ImportFromEpsg(epsgCode);

            if (_context.Map.Layers.Count > 0)
            {
                  _context.Map.Layers.RemoveWithoutClosing(2);
                  _context.Map.Layers.RemoveWithoutClosing(1);
                _context.Map.Layers.RemoveWithoutClosing(0);
                _context.Legend.Layers.Remove(2);
                _context.Legend.Layers.Remove(1);
                _context.Legend.Layers.Remove(0);
            }

            int ly;
            if (bPutBDOnSeparateLayer)
                ly = CreateBDShapefile(ref pointID, ref bp, ref x, ref y);
            if (bPutDetailsOnSeparateLayer)
                ly = CreateDetailsShapefile(ref pointID, ref bp, ref x, ref y);
            //  if(bPutAreaOnSeparateLayer)
            //      ly = CreateAreaShapefile(shapefileStub, ref pointID, ref bp, ref x, ref y);
            if (bPutPointIDOnSeparateLayer)
                ly = CreatePointIDShapefile(ref pointID, ref bp, ref x, ref y);
            if (bPutPlotOnSeparateLayer)
                ly = CreatePolyShapefile(ref pointID, ref bp, ref x, ref y);
            
        }

        internal int CreatePolyShapefile(ref ArrayList pointID, ref ArrayList bp, ref List<double> x, ref List<double> y)
        {


            if (PlotsFeatureSet.Features.Count == 0)
            {
                fldIDXY = PlotsFeatureSet.Fields.Add("Point Parameters", AttributeType.String, 256, 256);
                blockIDp = PlotsFeatureSet.Fields.Add("BlockNo", AttributeType.String, 22, 22);
                plotIDp = PlotsFeatureSet.Fields.Add("PlotNo", AttributeType.String, 22, 22);
                plotOwnerp = PlotsFeatureSet.Fields.Add("PlotOwner", AttributeType.String, 42, 42);
                fldAreap = PlotsFeatureSet.Fields.Add("Area", AttributeType.Double, 22, 22);
            }
     //       {

                int nPoints = 0, nStart = nStartingPoint, nEnd = nStartingPoint;
                bool bnewShape = false;
                int shpIndex = 0;
                string Block = "", Plot = "", Area = "";
                int rotation = 45;
                double dis = 0.0, distance = 0.0;

                var feature = new Geometry(GeometryType.Polygon);
          //      for (int i = 0; i < x.Count; i++)
                    for (int i = nStartingPoint; i < nEndingPoint; i++)
                    {

                    if (pointID[i].ToString().Contains("Detail"))
                        continue;
                    if (pointID[i].ToString().Contains("ROW"))
                        continue;

                    var pnt = new Coordinate(x[i], y[i]);
                    feature.Points.Add(pnt);

                    if (nPoints > 0)
                    {
                        bnewShape = pointID[nStart].Equals(pointID[nEnd]);
                    }
                    nPoints++; nEnd++;

                    if (i > 0)
                    {
                        Geometrical geom = new Geometrical();
                        angle an = new angle(geom.BearingFromXY(x[i - 1], y[i - 1], x[i], y[i]));
                        rotation = an.degreeValue + 45;

                        if ((dis = geom.DistanceFromXY(x[i - 1], y[i - 1], x[i], y[i])) > distance)
                        {
                            distance = dis;
                        }
                    }

                    string s = bp[i].ToString();
                    if (s.Contains("Block"))
                        Block = s;
                    else if (s.Contains("Plot"))
                        Plot = s;


                    if (bnewShape)
                    {
                       // {
                            shpIndex = PlotsFeatureSet.Features.EditAdd(feature);
                            var geome = PlotsFeatureSet.Features[shpIndex].Geometry;

                            var fill = PlotsFeatureSet.Style.Fill;
                          //  fill.Color = System.Drawing.Color.White;
                            fill.Color = _context.Config.MeasuringFillColor;
                            var line = PlotsFeatureSet.Style.Line;
                            line.DashStyle = _context.Config.MeasuringLineStyle;
                         //   line.Color = Color.Black;
                            line.Color = _context.Config.MeasuringLineColor;
                            line.Width = _context.Config.MeasuringLineWidth;
                            var label = PlotsFeatureSet.Labels.Style;
                            label.FrameVisible = false;

                            string xy = "";
                            for (int ns = nStart; ns < nEnd; ns++)
                            {
                                xy += pointID[ns].ToString() + " " + x[ns].ToString() + " " + y[ns].ToString() + Environment.NewLine;
                            }
                            Area = areaForm(PlotsFeatureSet.Features[shpIndex].Geometry.Area);
                            Coordinate xp = geome.Centroid;
                  //          cgeom.
                            PlotsFeatureSet.StartEditingTable();
                            PlotsFeatureSet.Features[shpIndex].SetValue(blockID, shpIndex);
                            PlotsFeatureSet.Features[shpIndex].SetValue(plotID, Plot);
                            PlotsFeatureSet.Features[shpIndex].SetValue(plotOwner, shpIndex.ToString());
                            PlotsFeatureSet.Features[shpIndex].SetValue(fldArea, Area);
                            PlotsFeatureSet.Features[shpIndex].SetValue(fldIDXY, xy);
                         //   PlotsFeatureSet.Labels.FloatNumberFormat = 
                            PlotsFeatureSet.Labels.AvoidCollisions = true;
                            PlotsFeatureSet.Labels.AutoOffset = true;
                            PlotsFeatureSet.Labels.RemoveDuplicates = true;
                            PlotsFeatureSet.Labels.Visible = true;
                            PlotsFeatureSet.Labels.Items.Add(Area, xp.X, xp.Y);
                          PlotsFeatureSet.StopEditingShapes();
                      //  }
                            Block = "";
                            Plot = "";
                            Area = "";
                     //   }
                        bnewShape = false;
                        feature = new Geometry(GeometryType.Polygon);
                        nStart = i + 1; nEnd = i + 1; nPoints = 0;
                    }
                }

                    var layers = _context.Map.Layers;
                    PlotsLayerHandle = _context.Map.Layers.Add(PlotsFeatureSet);
                     if (_context.Legend.Layers.Current.Name == "")
                    {
                     _context.Legend.Layers.Current.Name = PlotsLayerFile;
                   }

                    _context.Map.Legend.ShowLabels = true;
                    _context.Map.Redraw();
                    PlotsFeatureSet.SaveAs(PlotsLayerFile);

                return PlotsLayerHandle;
          //  }
        }
        internal int CreatePointIDShapefile(ref ArrayList pointID, ref ArrayList bp, ref List<double> x, ref List<double> y)
        {

            int eastrot = 0;
            int northrot = 0;



            {
                int rotation = 45;

                if(PointIDFeatureSet.Features.Count == 0)
                {
                    fPID = PointIDFeatureSet.Fields.Add("PointID", AttributeType.String, 12, 12);
                    fldX = PointIDFeatureSet.Fields.Add("X", AttributeType.Double, 9, 12);
                    fldY = PointIDFeatureSet.Fields.Add("Y", AttributeType.Double, 9, 12);
                }
                //      for (int i = 0; i < x.Count; i++)
                for (int i = nStartingPoint; i < nEndingPoint; i++)
                {
                    if (pointID[i].ToString().Contains("Detail"))
                        continue;
                    if (pointID[i].ToString().Contains("ROW"))
                        continue;
                    //     if (pointID[i].ToString().Contains("border"))
                //        continue;

                    if (i > 0)
                    {
                        Geometrical geom = new Geometrical();
                        angle an = new angle(geom.BearingFromXY(x[i - 1], y[i - 1], x[i], y[i]));
                        rotation = an.degreeValue + 50;
                        eastrot = an.degreeValue - 90;
                        northrot = an.degreeValue;
                    }

                    var feature = new Geometry(GeometryType.Point);
                    var pnt = new Coordinate(x[i], y[i]);
                    feature.Points.Add(pnt);
                    int shpIndex = 0;
                    {
                        PointIDFeatureSet.StartEditingTable();
                        var marker = PointIDFeatureSet.Style.Marker;
                        marker.FrameVisible = true;
                        marker.Type = MarkerType.Vector;

                        var label = PointIDFeatureSet.Labels.Style;
                        label.FrameVisible = false;
                        shpIndex = PointIDFeatureSet.Features.EditAdd(feature);
                        PointIDFeatureSet.Features[shpIndex].SetValue(fPID, pointID[i]);
                        PointIDFeatureSet.Features[shpIndex].SetValue(fldX, (pnt.X));
                        PointIDFeatureSet.Features[shpIndex].SetValue(fldY, (pnt.Y));
                        PointIDFeatureSet.Labels.OffsetX = 10;
                        PointIDFeatureSet.Labels.OffsetY = 10;
                        PointIDFeatureSet.Labels.ScaleLabels = true;

                        if (pointID[i].ToString().Contains("border"))
                        {
                            string pi = x[i].ToString() + Environment.NewLine + y[i].ToString();
                            PointIDFeatureSet.Labels.Items.Add(pi, x[i], y[i], rotation);
                        }
                        else
                            PointIDFeatureSet.Labels.Items.Add(pointID[i].ToString(), x[i], y[i], rotation);

                        PointIDFeatureSet.Labels.AutoOffset = true;
                        PointIDFeatureSet.Labels.Visible = true;
                        PointIDFeatureSet.Labels.RemoveDuplicates = true;

                   //     PointIDFeatureSet.StopEditingTable();
                    }
                }


            }

            var layers = _context.Map.Layers;
            PointIDLayerHandle = _context.Map.Layers.Add(PointIDFeatureSet);
            if (_context.Legend.Layers.Current.Name == "")
            {
                _context.Legend.Layers.Current.Name = PointIDLayerFile;
            }

            _context.Map.Legend.ShowLabels = true;
            _context.Map.Redraw();

            PointIDFeatureSet.SaveAs(PointIDLayerFile);
            return PointIDLayerHandle;

        }
        internal int CreateAreaShapefile(ref ArrayList pointID, ref ArrayList bp, ref List<double> x, ref List<double> y)
        {

            if(AreaFeatureSet.Features.Count == 0)
            {
                pID = AreaFeatureSet.Fields.Add("PointID", AttributeType.String, 12, 12);
                fldXArea = AreaFeatureSet.Fields.Add("X", AttributeType.Double, 9, 12);
                fldYArea = AreaFeatureSet.Fields.Add("Y", AttributeType.Double, 9, 12);
                blockID = AreaFeatureSet.Fields.Add("BlockNo", AttributeType.String, 12, 12);
                plotID = AreaFeatureSet.Fields.Add("PlotNo", AttributeType.String, 12, 12);
                plotOwner = AreaFeatureSet.Fields.Add("PlotOwner", AttributeType.String, 42, 42);
                fldArea = AreaFeatureSet.Fields.Add("Area", AttributeType.Double, 22, 22);
            }
            {

                int nPoints = 0, nStart = 0, nEnd = 0;
                bool bnewShape = false;
                int shpIndex = 0;
                string Block = "", Plot = "", Area = "";
                int rotation = 45;
                var feature = new Geometry(GeometryType.Polygon);
                //      for (int i = 0; i < x.Count; i++)
                for (int i = nStartingPoint; i < nEndingPoint; i++)
                {

                    if (pointID[i].ToString().Contains("Detail"))
                        continue;
                    if (pointID[i].ToString().Contains("ROW"))
                        continue;
                    var pnt = new Coordinate(x[i], y[i]);
                    feature.Points.Add(pnt);
                    shpIndex = AreaFeatureSet.Features.EditAdd(feature);
                    AreaFeatureSet.Features[shpIndex].SetValue(pID, pointID[i].ToString());
                    AreaFeatureSet.Features[shpIndex].SetValue(fldX, (pnt.X));
                    AreaFeatureSet.Features[shpIndex].SetValue(fldY, (pnt.Y));
                 //   AreaFeatureSet.
                    if (nPoints > 0)
                    {
                        bnewShape = pointID[nStart].Equals(pointID[nEnd]);
                    }
                    nPoints++; nEnd++;

                    if (i > 0)
                    {
                   //     Geometrical geom = new Geometrical();
                        an = new angle(geom.BearingFromXY(x[i - 1], y[i - 1], x[i], y[i]));
                        rotation = an.degreeValue;
                    }


                    if (bnewShape)
                    {
                        {
                            double area = AreaFeatureSet.Features[shpIndex].Geometry.Area;
                            AreaFeatureSet.Features[shpIndex].SetValue(blockID, Block);
                            AreaFeatureSet.Features[shpIndex].SetValue(plotID, Plot);
                            AreaFeatureSet.Features[shpIndex].SetValue(plotOwner, shpIndex.ToString());
                            AreaFeatureSet.Features[shpIndex].SetValue(fldArea, area);
                            AreaFeatureSet.Labels.Generate(Area, LabelPosition.LongestSegement);
                        }
                        bnewShape = false;
                        nStart = i + 1; nEnd = i + 1; nPoints = 0;
                    }
                }

                var layers = _context.Map.Layers;
                AreaLayerHandle = _context.Map.Layers.Add(AreaFeatureSet);
                if (_context.Legend.Layers.Current.Name == "")
                {
                    _context.Legend.Layers.Current.Name = AreaLayerFile;
                }

                _context.Map.Legend.ShowLabels = true;
                _context.Map.Redraw();
                AreaFeatureSet.SaveAs(AreaLayerFile);

                return AreaLayerHandle;
            }
        }
        internal int CreateDetailsShapefile(ref ArrayList pointID, ref ArrayList bp, ref List<double> x, ref List<double> y)
        {

            int NumDetails = 0;
            //      for (int i = 0; i < x.Count; i++)
            for (int i = nStartingPoint; i < nEndingPoint; i++)
                if (pointID[i].ToString().Contains("Detail"))
                    NumDetails++;
            if (NumDetails == 0)
                return 0; // no details to plot returns 

            var fill = DetailsFeatureSet.Style.Fill;
            fill.Color = Color.White;
            fill.Type = FillType.Hatch;
            //fill.BackgroundHatchColor = Color.Moccasin;
         //   fill.BackgroundHatchTransparent = false;

            {

                int nPoints = 0, nStart = 0, nEnd = 0;
                bool bnewShape = false;
                int shpIndex = 0;
                var feature = new Geometry(GeometryType.Polygon);
                //      for (int i = 0; i < x.Count; i++)
                for (int i = nStartingPoint; i < nEndingPoint; i++)
                {
                    if (pointID[i].ToString().Contains("Detail"))
                        continue;
                    if (pointID[i].ToString().Contains("ROW"))
                        continue;
                    var pnt = new Coordinate(x[i], y[i]);
                    feature.Points.Add(pnt);

                    if (nPoints > 0)
                    {
                        bnewShape = pointID[nStart].Equals(pointID[nEnd]);
                    }
                    nPoints++; nEnd++;

                    if (bnewShape)
                    {

                        shpIndex = DetailsFeatureSet.Features.EditAdd(feature);
                        bnewShape = false;
                        feature = new Geometry(GeometryType.Polygon);
                        nStart = i + 1; nEnd = i + 1; nPoints = 0;
                    }
                }


                var layers = _context.Map.Layers;
                DetailsLayerHandle = _context.Map.Layers.Add(DetailsFeatureSet);
                if (_context.Legend.Layers.Current.Name == "")
                {
                    _context.Legend.Layers.Current.Name = DetailsLayerFile;
                }
                _context.Map.Redraw();
                _context.Map.Legend.ShowLabels = true;
                DetailsFeatureSet.SaveAs(DetailsLayerFile);

                return DetailsLayerHandle;
            }
        }
        internal int CreateBDShapefile(ref ArrayList pointID, ref ArrayList bp, ref List<double> x, ref List<double> y)
        {

            {
                int rotation = 45;
                int nPoints = 0, nStart = 0;
                double distance = 0.0;

                //      for (int i = 0; i < x.Count-1; i++)
                for (int i = nStartingPoint; i < nEndingPoint - 1; i++)
                {
                    if (pointID[i].ToString().Contains("Detail"))
                        continue;
                    if (pointID[i].ToString().Contains("ROW"))
                        continue;
                    if (pointID[i].ToString().Contains("border"))
                        continue;

                    String s1 = pointID[i].ToString();
                    String s2 = pointID[nStart].ToString();
                    if (nPoints > 0)
                        if (s1 == s2)
                        {
                            nStart = i + 1;
                            nPoints = 0;
                            continue;
                        }

                    nPoints++;

                    var feature = new Geometry(GeometryType.Polyline);
                    var pnt = new Coordinate(x[i], y[i]);
                    feature.Points.Add(pnt);

                    pnt = new Coordinate(x[i + 1], y[i + 1]);
                    feature.Points.Add(pnt);
                    int shpIndex = BDFeatureSet.Features.EditAdd(feature);
                    var label = BDFeatureSet.Labels.Style;

                    var line = BDFeatureSet.Style.Line;
                    line.DashStyle = _context.Config.MeasuringLineStyle;
                    line.Color = _context.Config.MeasuringLineColor;
                    line.Width = _context.Config.MeasuringLineWidth;
                    label.FrameVisible = false;
                    BDFeatureSet.Labels.ScaleLabels = true;


                    //  label.FrameVisible = _context.Config.f
                    //   BDFeatureSet.Labels.DynamicVisibility = true;
                    distance = geom.DistanceFromXY(x[i], y[i], x[i + 1], y[i + 1]);
                    double xm = (x[i + 1] + x[i]) / 2.0;
                    double ym = (y[i + 1] + y[i]) / 2.0;

                    string bd = distForm(distance) + "@" + brgtrf(geom.BearingFromXY(x[i], y[i], x[i + 1], y[i + 1]));

                    if (distance < 14)// its corner piece
                    {
                        rotation = an.degreeValue;
                        xm = x[i] + 0.5 * distance * Math.Sin(an.radianValue);
                        ym = y[i] + 0.5 * distance * Math.Cos(an.radianValue);

                        BDFeatureSet.Labels.OffsetX = 30;
                        BDFeatureSet.Labels.OffsetY = 30;
                    }
                    else
                    {
                        rotation = an.degreeValue - 90;
                        BDFeatureSet.Labels.OffsetX = 10;
                        BDFeatureSet.Labels.OffsetY = 10;
                    }

                    BDFeatureSet.Labels.Visible = true;
                    BDFeatureSet.Labels.RemoveDuplicates = true;
                    BDFeatureSet.Labels.Items.Add(bd, xm, ym, rotation);

                }


            }

            var layers = _context.Map.Layers;
            BDLayerHandle = _context.Map.Layers.Add(BDFeatureSet);
            if (_context.Legend.Layers.Current.Name == "")
            {
                _context.Legend.Layers.Current.Name = BDLayerFile;
            }
            _context.Map.Legend.ShowLabels = true;
            _context.Map.Redraw();


            BDFeatureSet.SaveAs(BDLayerFile);
            return BDLayerHandle;

        }
        internal int CreateRoadShapefile(ref ArrayList pointID, ref ArrayList bp, ref List<double> x, ref List<double> y)
        {

           // {
                int rotation = 45;
                int nPoints = 0, nStart = 0;

                //      for (int i = 0; i < x.Count-1; i++)
                for (int i = nStartingPoint; i < nEndingPoint - 1; i++)
                {
                    if (!bp[i].ToString().Contains("Road"))
                        continue;

                    String s1 = pointID[i].ToString();
                    String s2 = pointID[nStart].ToString();
                    if (nPoints > 0)
                        if (s1 == s2)
                        {
                            nStart = i + 1;
                            nPoints = 0;
                            continue;
                        }

                    nPoints++;

                    var feature = new Geometry(GeometryType.Polyline);
                    var pnt = new Coordinate(x[i], y[i]);
                    feature.Points.Add(pnt);

                    pnt = new Coordinate(x[i + 1], y[i + 1]);
                    feature.Points.Add(pnt);
                    int shpIndex = RoadFeatureSet.Features.EditAdd(feature);
                    var label = RoadFeatureSet.Labels.Style;

                    var line = RoadFeatureSet.Style.Line;
                    line.DashStyle = _context.Config.MeasuringLineStyle;
                    line.Color = _context.Config.MeasuringLineColor;
                    line.Width = _context.Config.MeasuringLineWidth;
                    line.DashStyle = _context.Config.MeasuringLineStyle;
                    label.FrameVisible = false;
                    RoadFeatureSet.Labels.ScaleLabels = true;


                    rotation = an.degreeValue - 90;
                    RoadFeatureSet.Labels.OffsetX = 10;
                    RoadFeatureSet.Labels.OffsetY = 10;

                    RoadFeatureSet.Labels.Visible = true;
                    RoadFeatureSet.Labels.RemoveDuplicates = true;
                    RoadFeatureSet.Labels.Items.Add(pointID[i].ToString(), x[i], y[i], rotation);

                }
                addAttributeColumns(RoadFeatureSet, dataTable);
       //     }

            var layers = _context.Map.Layers;
            RoadLayerHandle = _context.Map.Layers.Add(RoadFeatureSet);
            if (_context.Legend.Layers.Current.Name == "")
            {
                _context.Legend.Layers.Current.Name = RoadLayerFile;
            }
            _context.Map.Legend.ShowLabels = true;
            _context.Map.Redraw();


            BDFeatureSet.SaveAs(BDLayerFile);
            return BDLayerHandle;

        }
        internal string brgForm(double rad)
        {

            an = new angle(rad);
            string bearing = "";
            var bf = _context.Map.Measuring.Options;

            if (_context.Map.Measuring.Options.AngleFormat == AngleFormat.Degrees)
            {
                bearing = an.degreeValue.ToString("000°");
            }
            else if (_context.Map.Measuring.Options.AngleFormat == AngleFormat.Minutes)
            {
                bearing = an.degreeValue.ToString("000°") + " " + an.minuteValue.ToString("00") + "' ";
            }
            else if (_context.Map.Measuring.Options.AngleFormat == AngleFormat.Seconds)
            {
                bearing = an.degreeValue.ToString("000°") + " " + an.minuteValue.ToString("00") + "' " + an.secondValue.ToString("00.00") + '"';
            }
            else if (_context.Map.Measuring.Options.AngleFormat == AngleFormat.Radians)
            {
                bearing = an.radianValue.ToString("#0.000000");
            }
            return bearing;
        }
        internal string distForm(double dis)
        {
            if(_context.Map.Measuring.Options.LengthUnits == LengthDisplay.American)
            {
                return "";
            }
            else if(_context.Map.Measuring.Options.LengthUnits == LengthDisplay.Metric)
            {
                return dis.ToString("#0.000") + "m";

            }
            return "";
        }
        internal string areaForm(double area)
        {
            if (_context.Map.Measuring.Options.AreaUnits == AreaDisplay.Metric)
            {
                return area.ToString("#0.000") + "sq.m";

            }
            else if (_context.Map.Measuring.Options.AreaUnits == AreaDisplay.Hectars)
            {
                area = area / 10000.00;
                return area.ToString("#0.000") + "Ha";
            }

            else if (_context.Map.Measuring.Options.AreaUnits == AreaDisplay.American)
            {
                return area.ToString("#0.000") + "sq.m";
            }

              return "";
        }
        private string  brgtrf(double rad)
        {
            var bf = _context.Map.Measuring.Options;
            switch (bf.BearingType)
            {
                case BearingType.Absolute:
                    {
                        return brgForm(rad);
                    }
             //       break;
                case BearingType.ReducedNde:
                    {
                        if (rad <= 0.5 * Math.PI)
                            return "N" + brgForm(rad) + "E";
                        else if (rad > 0.5 * Math.PI || rad <= Math.PI)
                            return "S" + brgForm(Math.PI - rad) + "E";
                        else if (rad > Math.PI || rad <= 1.5 * Math.PI)
                            return "S" + brgForm(1.5 * Math.PI - rad) + "W";
                        else if (rad > 1.5 * Math.PI || rad <= 2.0 * Math.PI)
                            return "N" + brgForm(2.0 * Math.PI - rad) + "W";
                    }
                    break;
                case BearingType.ReducedNed:
                    {
                        if (rad <= 0.5 * Math.PI)
                            return "NE" + brgForm(rad) + "E";
                        else if (rad > 0.5 * Math.PI || rad <= Math.PI)
                            return "SE" + brgForm(Math.PI - rad);
                        else if (rad > Math.PI || rad <= 1.5 * Math.PI)
                            return "SW" + brgForm(1.5 * Math.PI - rad);
                        else if (rad > 1.5 * Math.PI || rad <= 2.0 * Math.PI)
                            return "NW" + brgForm(2.0 * Math.PI - rad);

                    }
                    break;
                case BearingType.Relative:
                    {
                        return brgForm(rad);
                    }
  //                  break;
                case BearingType.LeftAngle:
                    {
                        return brgForm(rad);
                    }
 //                   break;
                case BearingType.RightAngle:
                    {
                        return brgForm(rad);
                    }
 //                   break;
            }

            return "";
        }
        /// <summary>
        /// The toolbar button clicked event handler
        /// </summary>
        /// <param name="sender">
        /// The sender.
        /// </param>
        /// <param name="e">
        /// The menu item event arguments
        /// </param>
        private void Plugin_ItemClicked(object sender, MenuItemEventArgs e)
        {

            switch (e.ItemKey)
            {
                case MenuKeys.ShowTopoPluginWindow:
                    {

                    // Clicked on the toolbar button
                   MessageService.Current.Info("Hello from TopoGIS plugin");
                    this.AddDockWindowToPanels();
                    break;
                    }
                case MenuKeys.OpenDataFile:
                    {

                        OpenFileDialog openShapeDialog = new OpenFileDialog(); //not necessary if you drag/dropped an OpenFileDialog from the Toolbox
                        openShapeDialog.Filter = "All Files (*.*)|*.*|Text Files (*.txt)|*.txt|tcsv Files (*.tcsv)|*.tcsv";
                        openShapeDialog.InitialDirectory = Environment.GetFolderPath(System.Environment.SpecialFolder.MyDocuments) + "\\TopoGraphicxGIS";
                        openShapeDialog.ShowHelp = true;
                        openShapeDialog.FilterIndex = 2;
                        openShapeDialog.CheckFileExists = false;
                        if (openShapeDialog.ShowDialog() == DialogResult.OK)
                        {
                            datafilepath = openShapeDialog.FileName;
                        }
                //        if(di == null)
                  //          di = new DataInput(this);

                        string ext = Path.GetExtension(datafilepath);
                        if (ext.Contains(".txt"))
                            readlegacyfile(datafilepath);
                        else if (ext.Contains(".csv"))
                            readfromcsv(datafilepath);
                        else if (ext.Contains(".csv"))
                            readfromcsv(datafilepath);
                        break;      
                    }

            case MenuKeys.CreateShapefile:
                    {

                    if (di.dataGridView1.Rows.Count < 1)
                    {
                    System.Windows.Forms.MessageBox.Show("No data source selected");
                    return;
                    }
                    CreateShapefiles();
                  break;
                   }
            case MenuKeys.SaveShapefileAs:
                   //       sf.SaveAs(GetFileName(@"c:\polygons.shp", sf.CdlgFilter), null);
                  break;
             case MenuKeys.ManualDataInput:
                  {
                      if(!di.Visible)
                          di.ShowDialog();
                    if (di.DialogResult == DialogResult.OK)
                    {
                        for (int i = 0; i < di.dataGridView1.RowCount; i++)
                        {
                            pointID.Add(di.dataGridView1.Rows[i].Cells["pointID"]);
                            x.Add(Convert.ToDouble(di.dataGridView1.Rows[i].Cells["X"]));
                            y.Add(Convert.ToDouble(di.dataGridView1.Rows[i].Cells["Y"]));
                            bp.Add(di.dataGridView1.Rows[i].Cells["PB"]);
                        }
                    }
                    break;
                  }
            case MenuKeys.TopoGISPluginHelp:
                    //   AboutBox ab = new AboutBox();
                    //  ab.ShowDialog();
                    break;
           }
        }

        public void readlegacyfile(string fn)
        {
            if (!File.Exists(fn))
            {
                System.Windows.Forms.MessageBox.Show("Couldn't file the file: " + fn);
                return;
            }
            else
            {

                if (di == null)
                    di = new DataInput(this);
                shapefileStub = Path.GetFileNameWithoutExtension(fn);
                PlotsLayerFile = shapefileStub + "PlotLayer";
                AreaLayerFile = shapefileStub + "AreaLayer";
                PointIDLayerFile = shapefileStub + "PlotIDLayer";
                BDLayerFile = shapefileStub + "BDLayer";
                DetailsLayerFile = shapefileStub + "DetailsLayer";
                RoadLayerFile = shapefileStub + "RoadLayer";

                // Open the file to read from. 
                using (StreamReader sr = File.OpenText(fn))
                {
                    string s = "";
                    while ((s = sr.ReadLine()) != null)
                    {
                        string[] sa = s.Split(',');
                        pointID.Add(sa[0]);
                        y.Add(Convert.ToDouble(sa[1]));
                        x.Add(Convert.ToDouble(sa[2]));
                        bp.Add(sa[3]);

                        // populate all the rows of our data table. 

                        di.dataGridView1.Rows.Add(sa);
                    }
                }

            }
            _context.Map.Projection.TryAutoDetectEpsg(out epsgCode);
            if (epsgCode != -1)
            {
                if (di.listBox1.Items.Count >= 1)
                    di.listBox1.Items.Clear();
                var pr = _context.Map.Projection;

                di.listBox1.Items.Add("EPSG CODE:" + epsgCode.ToString());
                di.listBox1.Items.Add("**");
                di.listBox1.Items.Add("PROJECTION NAME:" + pr.ProjectionName);
                di.listBox1.Items.Add("**");
                di.listBox1.Items.Add("PROJ4:" + pr.ExportToProj4());
                di.listBox1.Items.Add("**");
                di.listBox1.Items.Add("WKT" + pr.ExportToWkt());
                di.listBox1.Items.Add("**");
                di.listBox1.Items.Add("ESRI WKT:" + pr.ExportToEsri());
            }
            else
            {
                var pr = _context.Map.Projection;

                di.listBox1.Items.Add("NO PROJECTION SELECTED");
                di.listBox1.Items.Add("**");

            }

            di.Text = datafilepath;
            di.Show();

        }
        public void readfromcsv(string fn)
        {
       // made an external data

            if (!File.Exists(fn))
            {
                MessageBox.Show("Could not find file: " + fn);
            }
            else
            {
                var myFile = new StreamReader(fn);
                string myLine = myFile.ReadLine();
                char[] delimiters = new Char[] { ' ', ',', ':', '\t' };
                string[] myFeatureTag = myLine.Split(delimiters);

                for (int i = 0; i < myFeatureTag.Count(); i++)
                    dataTable.Columns.Add(new DataColumn(myFeatureTag[i].ToUpper(), typeof(string)));
                // Set columns of attribute table



                while ((myLine = myFile.ReadLine()) != null)
                {
                    var myArray = myLine.Split(delimiters);
                    for (int i = 0; i < myArray.Count(); i++)
                        dataTable.Columns.Add(new DataColumn(myArray[i], typeof(string)));
                }
            }
            ConvertUTMDataTableToShapefile();
        }
        private int ConvertUTMDataTableToShapefile()
        {
            if (di == null)
                di = new DataInput(this);
            // See if table has the lat, long columns
            if (dataTable.Columns.Contains("EASTING") & dataTable.Columns.Contains("NORTHINGg"))
            {

                // Set columns of attribute table
        //        DataTable datatable = excelTable.Clone();
                string[] sa = new string[4];

                foreach (DataRow excelRow in dataTable.Rows)
                {

                    pointID.Add( (sa[0] = excelRow["pointID"].ToString()) );
                    y.Add(Double.Parse( (sa[1]= excelRow["nothing"].ToString()) ));
                    x.Add(Double.Parse( (sa[2] = excelRow["easting"].ToString()) ));
                    bp.Add( (sa[3]= excelRow["comment"].ToString()) );

                    // populate gridview table. 
                    di.dataGridView1.Rows.Add(excelRow);
               //     di.dataGridView1.Rows.Add(sa);
                }
                return 0;
            }
            return 0;
        }
        internal void addAttributeColumns(FeatureSet fs, DataTable dt)
        {
            if (dt.Rows.Count == 0)
                return;

            List<int> index = new List<int>();
            int i=0;
            foreach (DataColumn column in dt.Columns)
                index[i++] = fs.Fields.Add(column.ColumnName, AttributeType.String, 12, 12);
            i = 0;
            int sindex = 0;
            foreach(DataRow datarow in dt.Rows)
            {
                foreach (DataColumn column in dt.Columns)
                {
                    fs.Features[sindex].SetValue(index[i], datarow[column.Caption]);
                    i++;
                }
                sindex++;
            }



        }
        #endregion
    }
}