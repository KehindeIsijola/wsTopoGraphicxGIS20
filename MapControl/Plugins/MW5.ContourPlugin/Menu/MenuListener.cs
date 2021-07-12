// --------------------------------------------------------------------------------------------------------------------
// <copyright file="MenuListener.cs" company="MapWindow OSS Team - www.mapwindow.org">
//   MapWindow OSS Team - 2015
// </copyright>
// <summary>
//   The menu listener.
// </summary>
// --------------------------------------------------------------------------------------------------------------------

namespace MW5.ContourPlugin
{
    #region
    using System;
    using System.Windows.Forms;
    using System.Collections.Generic;
    using System.IO;
    using System.Data;
    using System.Linq;
    using System.Text;
    using System.Threading.Tasks;
    using System.Threading;

    using MW5.Api.Concrete;
    using MW5.Api.Interfaces;
    using MW5.Api.Enums;
    using MW5.Api.Map;
    using MW5.Plugins;
    using MW5.Plugins.Enums;
    using MW5.Plugins.Events;
    using MW5.Plugins.Concrete;
    using MW5.Plugins.Interfaces;
    using MW5.Plugins.Services;
    using MW5.Services.Views;
    using MW5.Projections.Forms;
    using MW5.Projections.Helpers;
    using MW5.ContourPlugin.Properties;
    using MW5.ContourPlugin.Menu;
    #endregion
class StatusChecker
{
    int invokeCount, maxCount;

    public StatusChecker(int count)
    {
        invokeCount  = 0;
        maxCount = count;
    }

    // This method is called by the timer delegate.
    public void CheckStatus(Object stateInfo)
    {
        AutoResetEvent autoEvent = (AutoResetEvent)stateInfo;
        Console.WriteLine("{0} Checking status {1,2}.", 
            DateTime.Now.ToString("h:mm:ss.fff"), 
            (++invokeCount).ToString());

        if(invokeCount == maxCount)
        {
            // Reset the counter and signal Main.
            invokeCount  = 0;
            autoEvent.Set();
        }
    }
}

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
        private const string DOCKPANELKEY = "DockPanel-1d878419-a089-46e6-b6c8-d6b761e39eb9";

        #endregion

        #region Fields

        /// <summary>
        ///     The application context.
        /// </summary>
        private readonly IAppContext _context;

        /// <summary>
        ///     The message service.
        /// </summary>
        private readonly IMessageService _messageService;

        /// <summary>
        ///     A user control as a sample for a dockable window.
        /// </summary>
 //       private readonly SampleDockWindow _sampleDockWindow;

        /// <summary>
        /// The _plugin.
        /// </summary>
        private readonly InitPlugin _plugin;

        ContourGridValues di = null;
        string datafilepath = Environment.GetFolderPath(System.Environment.SpecialFolder.MyDocuments) + @"Contour.csv";
        
  //      int fldIDC;
        int contourLayerHandle = -1;
        string contourfileStub;
        string contourLayerFile;
        int epsgCode = 0;


        public int nCols;
        public int nRows;
        double maxz=0.0, minz = 0.0;
        public double _lowerLeft_X = 100;
        public double _lowerLeft_Y = 100;
        public double GridInterval = 100.0;
        public int contourCount = 9;

        double pxmin = 0.0;
        double pymin = 0.0;
        double pxmax = 0.0;
        double pymax = 0.0;
      
        public double[] x;
        public double[] y;
        public double[,] d;
        public double[] z;
        double[] maxZ;
        int[] locmaxZ;

        string myLine;
        char[] delimiters = new Char[] { ',', ':', '\t' };
        bool ReadingFromBlank = false;
        bool ReadingFromFile = false;

        public List<FeatureSet> ContourFeatureSet = new List<FeatureSet>();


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
        public MenuListener(IAppContext context, InitPlugin plugin, IMessageService messageService/*, SampleDockWindow sampleDockWindow*/)
        {
            if (context == null)
            {
                throw new ArgumentNullException("context");
            }

            if (plugin == null)
            {
                throw new ArgumentNullException("plugin");
            }

            if (messageService == null)
            {
                throw new ArgumentNullException("messageService");
            }

  //          if (sampleDockWindow == null)
  //          {
 //               throw new ArgumentNullException("sampleDockWindow");
  //          }

            // Save to local properties:
            _context = context;
            _messageService = messageService;
  //          _sampleDockWindow = sampleDockWindow;
            _plugin = plugin;

            // Create event handlers:
            plugin.ItemClicked += Plugin_ItemClicked;
            plugin.MouseDown += plugin_MouseDown;
            plugin.MouseUp += plugin_MouseUp;
        }

        void plugin_MouseUp(IMuteMap map, MouseEventArgs e)
        {
         //   throw new NotImplementedException();
            _context.Map.PixelToProj(Convert.ToDouble(e.X), Convert.ToDouble(e.Y), out _lowerLeft_X, out _lowerLeft_Y);
            di.textBox1.Text = _lowerLeft_X.ToString();
            di.textBox2.Text = _lowerLeft_Y.ToString();
            di.Show();
        }

        void plugin_MouseDown(IMuteMap map, MouseEventArgs e)
        {
            //throw new NotImplementedException();
        }

        #endregion
#region display progress
        public AlertForm af = new AlertForm();

#endregion
        #region Methods
/*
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
            var panel = panels.Add(_sampleDockWindow, DOCKPANELKEY, _plugin.Identity);
            panel.Caption = "Template dock window";
            panel.SetIcon(Resources.ico_template);

            // TODO: Read configuration setting to show the window like the last time:
            var preview = panels.Preview;
            if (preview != null && preview.Visible)
            {
                panel.DockTo(preview, DockPanelState.Tabbed, 150);
            }

            panels.Unlock();

            _sampleDockWindow.Write("AddDockWindowToPanels", "Add to panel");
        }
        */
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
                case MenuKeys.OpenBlankData:
                    {
                        if (ReadingFromFile)
                            break;
                        if (di == null)
                            di = new ContourGridValues(this);
                        datafilepath = Environment.GetFolderPath(System.Environment.SpecialFolder.MyDocuments) + @"Contour.csv";
                        di.Text = datafilepath;
                        di.Show();
                        di.dataGridView1.EditMode = DataGridViewEditMode.EditOnEnter;
                        di.checkedListBox1.SetItemChecked(0, true);
                        AddColumns();
                        ReadingFromBlank = true;
                        di.checkedListBox1.Visible = true;
                        di.buttonSaveAs.Visible = true;
                    }
                    break;
                case MenuKeys.OpenDataFile:
                    {
                        if (ReadingFromBlank)
                            break;
                        OpenFileDialog openShapeDialog = new OpenFileDialog(); //not necessary if you drag/dropped an OpenFileDialog from the Toolbox
                        openShapeDialog.Filter = "All Files (*.*)|*.*|Text Files (*.csv)|*.csv|Text Files (*.txt)|*.txt";
                        openShapeDialog.InitialDirectory = Environment.GetFolderPath(System.Environment.SpecialFolder.MyDocuments) + "\\TopoGraphicxGIS";
                        openShapeDialog.ShowHelp = true;
                        openShapeDialog.FilterIndex = 1;
                        openShapeDialog.CheckFileExists = false;
                        if (openShapeDialog.ShowDialog() == DialogResult.OK)
                        {
                            datafilepath = openShapeDialog.FileName;
                        }

                        string ext = Path.GetExtension(datafilepath);
                        if (ext.Contains(".txt"))
                            readfromtxt(datafilepath);
                        else if (ext.Contains(".csv"))
                            readfromcsv(datafilepath);
                     //   else if (ext.Contains(".csv"))
                     //       readfromcsv(datafilepath);
                        ReadingFromFile = true;
                        break;
                    }

            }
        }
        public bool CheckEmptyCell(int rowIndex)
        {
            for (int i = 0; i < di.dataGridView1.Rows[rowIndex].Cells.Count; i++)
            {
                if (di.dataGridView1.Rows[rowIndex].Cells[i].Value.ToString().Length == 0)
                    return true;
            }
            return false;
        }
        private void AddColumns()
        {
  //          di.dataGridView1.Rows.Clear();
            if (di.checkedListBox1.GetItemChecked(0))//regular z data structure
            { 
                myArray = new string[21];
                di.dataGridView1.ColumnCount = 21;
                for (int i = 0; i <= 20; i++)
                    {
                    di.dataGridView1.Columns[i].Name = "z"+i.ToString();
                    myArray[i] = "";
                    }
                di.dataGridView1.Rows.Add(myArray);

            }
            else if (di.checkedListBox1.GetItemChecked(1))// column z data structure
            {
                  myArray = new string[2];
                  di.dataGridView1.ColumnCount = 2;
                  di.dataGridView1.Columns[0].Name = "Col Number(integer)";
                  di.dataGridView1.Columns[1].Name = "Spot Height(decimal)";
                  myArray[0] = "";
                  myArray[1] = "";
                  di.dataGridView1.Rows.Add(myArray);

            }
            else if (di.checkedListBox1.GetItemChecked(2))// column x-y-z data structure
            {
                  myArray = new string[4];
                  di.dataGridView1.ColumnCount = 4;
                  di.dataGridView1.Columns[0].Name = "Col Number(integer)";
                  di.dataGridView1.Columns[1].Name = "X-axis(decimal)";
                  di.dataGridView1.Columns[2].Name = "Y-axis(decimal)";
                  di.dataGridView1.Columns[3].Name = "Z-axis(decimal)";
                  myArray[0] = "";
                  myArray[1] = "";
                  myArray[2] = "";
                  myArray[3] = "";
                  di.dataGridView1.Rows.Add(myArray);

            }

        }
        public void SaveDataToFile()
        {
            SaveFileDialog sfd = new SaveFileDialog();
            sfd.DefaultExt = "csv";
            sfd.FileName = datafilepath;
            sfd.ShowDialog();
            datafilepath = sfd.FileName;
            StreamWriter sw = File.CreateText(datafilepath);
            sw.AutoFlush = true;

            if (di.checkedListBox1.GetItemChecked(0))//regular z data structure
            {
                for (int i = 0; i <= nRows; i++)
                {
                    for (int j = 0; j <= nCols; j++)
                    {
                        myArray[j] = di.dataGridView1.Rows[i].Cells[j].Value.ToString();
                    }
                    sw.WriteLine(myArray);
                }

            }
            else if (di.checkedListBox1.GetItemChecked(1))// column z data structure
            {
                for (int i = 0; i <= nRows; i++)
                //  for (int j = 0; j <= pParent.nCols; j++)
                {
                    myArray[0] = di.dataGridView1.Rows[i].Cells[0].Value.ToString();
                    myArray[1] = di.dataGridView1.Rows[i].Cells[1].Value.ToString();
                    sw.WriteLine(myArray);
                }

            }
            else if (di.checkedListBox1.GetItemChecked(2))// column x-y-z data structure
            {
                for (int i = 0; i <= nRows; i++)
                //  for (int j = 0; j <= nCols; j++)
                {
                    myArray[0] = di.dataGridView1.Rows[i].Cells[0].Value.ToString();
                    myArray[1] = di.dataGridView1.Rows[i].Cells[3].Value.ToString();
                    myArray[2] = di.dataGridView1.Rows[i].Cells[2].Value.ToString();
                    myArray[3] = di.dataGridView1.Rows[i].Cells[1].Value.ToString();
                    sw.WriteLine(myArray);
                }

            }
        }
        private void readfromblank()
        {
            y = new double[nRows + 1];
            x = new double[nCols + 1];
            d = new double[nCols + 1, nRows + 1];

            if (di.checkedListBox1.GetItemChecked(0))//regular z data structure
           {
                for (int i = 0; i <= nRows; i++)
                    for (int j = 0; j <= nCols; j++)
                    {
                        d[j, i] = Convert.ToDouble(di.dataGridView1.Rows[i].Cells[j].Value);
                        maxz = Math.Max(maxz, d[j, i]);
                        minz = Math.Min(minz, d[j, i]);
                    }

                // Coordinate system with x-axis increasing eating (+ right)
                //                        y-axis increaing north (+ north)
                // From Bottom-Right Point
                Griding();

                CCChanged();
                ContourFeatureSet[0].Projection.ImportFromEpsg(epsgCode);

            }
            else if (di.checkedListBox1.GetItemChecked(1))// column z data structure
            {
                for (int i = 0; i <= nRows; i++)
                  //  for (int j = 0; j <= nCols; j++)
                    {
                        int j = Convert.ToInt32(di.dataGridView1.Rows[i].Cells[0].Value);
                        d[j, i] = Convert.ToDouble(di.dataGridView1.Rows[i].Cells[1].Value);
                        maxz = Math.Max(maxz, d[j, i]);
                        minz = Math.Min(minz, d[j, i]);
                    }

                // Coordinate system with x-axis increasing eating (+ right)
                //                        y-axis increaing north (+ north)
                // From Bottom-Right Point
                Griding();

                CCChanged();
                ContourFeatureSet[0].Projection.ImportFromEpsg(epsgCode);

            }
            else if (di.checkedListBox1.GetItemChecked(2))// column x-y-z data structure
            {
                for (int i = 0; i <= nRows; i++)
                //  for (int j = 0; j <= nCols; j++)
                {
                    int j = Convert.ToInt32(di.dataGridView1.Rows[i].Cells[0].Value);
                    d[j, i] = Convert.ToDouble(di.dataGridView1.Rows[i].Cells[3].Value);
                    maxz = Math.Max(maxz, d[j, i]);
                    minz = Math.Min(minz, d[j, i]);
                    y[i] = Convert.ToDouble(di.dataGridView1.Rows[i].Cells[2].Value);
                    x[j] = Convert.ToDouble(di.dataGridView1.Rows[i].Cells[1].Value);
                }

                // Coordinate system with x-axis increasing eating (+ right)
                //                        y-axis increaing north (+ north)
                // From Bottom-Right Point
     //           Griding();

                CCChanged();
                ContourFeatureSet[0].Projection.ImportFromEpsg(epsgCode);

            }
        }
        public void readfromtxt(string fn)
        {

            int i, j = 0;
            if (!File.Exists(fn))
            {
                MessageBox.Show("Could not find file: " + fn);
            }
            else
            {
                using(var myFile = new StreamReader(fn))
                {
                    char[] delimiters = new Char[] { ',', ':', '\t' };
                    myLine = myFile.ReadLine();
                    var myArray = myLine.Split(delimiters);
                    nRows = int.Parse(myArray[0]);
                    nCols = int.Parse(myArray[1]);
#region PRELIMINARIES
                if (nRows < 2 || nCols < 2)
                {
                    MessageBox.Show("Rows and Column must be specified for text file: " + fn);
                    return;
                }
                x = new double[nCols + 1];
                y = new double[nRows + 1];
                d = new double[nCols + 1, nRows + 1];
                z = new double[contourCount + 1];
                maxZ = new double[nRows + 1];
                locmaxZ = new int[nRows + 1];
                // made an external data
                contourfileStub = Path.GetFileNameWithoutExtension(fn);
                contourLayerFile = contourfileStub + "ContourLayer";

                if (di == null)
                    di = new ContourGridValues(this);
                // add serial number column headers
                di.dataGridView1.ColumnCount = nRows;
                nRows--;
                for (i = 0; i < nRows; i++)
                {
                    di.dataGridView1.Columns[i].Name = i.ToString();
                }
#endregion
                    int numold = -1;
                    double maxold = 0.0;
                    double maxOld1 = 0.0;
                    while ((myLine = myFile.ReadLine()) != null)
                    {
                        myArray = myLine.Split(delimiters);
                        int num = int.Parse(myArray[0]);
                        if (num > numold)
                        {
                            numold = num;
                            maxold = 0.0;
                        }
                        double z1 = double.Parse(myArray[1]);

                        d[j, num] = z1;
                        maxz = Math.Max(maxz, d[j, num]);
                        minz = Math.Min(minz, d[j, num]);
                        maxZ[num] = Math.Max(d[j, num], maxZ[num]);
                        maxOld1 = maxZ[num] - maxold;

                        if (maxOld1 > 0.0001)
                        {
                            locmaxZ[num] = j;
                            maxold = maxZ[num];
                        }
                        j = j == nCols ? 0 : j++;
/*
                        if (j == nCols)
                        {
                            j = 0;
                        }
                        else
                        {
                            j++;
                        }*/
                    }
                }
            }
            var mynewArray = new string[nCols];
            int ntemp = nRows;
            for (j = 0; j <= nCols; j++)
            {
                for (i = 0; i <= ntemp; i++)
                    mynewArray[i] = d[j, i].ToString();
                di.dataGridView1.Rows.Add(mynewArray);
            }
            nRows = ntemp;
            #region PROJECTION
            // this section shows projection in effect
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
            #endregion

            di.Text = datafilepath;
//            di.textBox1.Text = _lowerLeft_X.ToString();
//            di.textBox2.Text = _lowerLeft_Y.ToString();
//            di.textBox3.Text = GridInterval.ToString();
//            di.textBox4.Text = contourCount.ToString();
            di.Show();

            // Coordinate system with x-axis increasing eating (+ right)
            //                        y-axis increaing north (+ north)
            // From Bottom-Right Point
            Griding();

            CCChanged();
            ContourFeatureSet[0].Projection.ImportFromEpsg(epsgCode);

        }
        public void readfromcsv(string fn)
        {
            // made an external data
            nCols = 0; nRows = -1;
            contourfileStub = Path.GetFileNameWithoutExtension(fn);
            contourLayerFile = contourfileStub + "ContourLayer";
            int i, j;

            if (di == null)
                di = new ContourGridValues(this);

 //           di.dataGridView1.Rows.Clear();
            if (!File.Exists(fn))
            {
                MessageBox.Show("Could not find file: " + fn);
            }
            else
            {
                var myFile = new StreamReader(fn);
                string myLine = myFile.ReadLine();
                //              char[] delimiters = new Char[] { ' ', ',', ':', '\t' };
                char[] delimiters = new Char[] { ',', ':', '\t' };
                string[] firstLine = myLine.Split(delimiters);

                // add serial number column headers
                di.dataGridView1.ColumnCount = firstLine.Count();
                for (i = 0; i < firstLine.Count(); i++)
                {
                    di.dataGridView1.Columns[i].Name = i.ToString();
                }
                nCols = firstLine.Count()-1;

                while ((myLine = myFile.ReadLine()) != null)
                {
                    var myArray = myLine.Split(delimiters);
                    di.dataGridView1.Rows.Add(myArray);
                }


            }
            #region PROJECTION
            // this section shows projection in effect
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
            #endregion

            di.Text = datafilepath;
 //           di.textBox1.Text = _lowerLeft_X.ToString();
  //          di.textBox2.Text = _lowerLeft_Y.ToString();
 //           di.textBox3.Text = GridInterval.ToString();
  //          di.textBox4.Text = contourCount.ToString();
            di.Show();


            y = new double[nRows+1];
            x = new double[nCols+1];
            d = new double[nCols+1, nRows+1];
            for (i = 0; i <= nRows; i++)
                for (j = 0; j <= nCols; j++)
                {
                    d[j, i] = Convert.ToDouble(di.dataGridView1.Rows[i].Cells[j].Value);
                    maxz = Math.Max(maxz, d[j, i]);
                    minz = Math.Min(minz, d[j, i]);
                }

            // Coordinate system with x-axis increasing eating (+ right)
            //                        y-axis increaing north (+ north)
            // From Bottom-Right Point
            Griding();

            CCChanged();
            ContourFeatureSet[0].Projection.ImportFromEpsg(epsgCode);

        }
        public void CCChanged()
        {
            Dofs();
            z = new double[contourCount + 1];
            for (int n = 1; n <= contourCount; n++)
            {
                double nn = Convert.ToDouble(n);
                double nc1 = Convert.ToDouble(contourCount);
                z[n] = nn * ((maxz - minz) / (nc1 + 1));
            }
        }
        public void Griding()
        {
            // Coordinate system with x-axis increasing eating (+ right)
            //                        y-axis increaing north (+ north)
            // From Bottom-Right Point
         //   nRows = d.GetUpperBound(1);
         //   nCols = d.GetLowerBound(1);

            for (int i = 0; i <= nRows; i++)
                y[i] = _lowerLeft_Y + GridInterval * i;
            for (int j = 0; j <= nCols; j++)
                x[j] = _lowerLeft_X + GridInterval * j;

            pxmin = x[0];// push westerly 10units
            pymin = y[0];// push southerly 10 units
            pxmax = x[nCols];// push easterly 10units
            pymax = y[nRows];// push northerly 10units
        }
        private void Dofs()
        {
            ContourFeatureSet.Clear();
            FeatureSet fs; 
            for (int t = 0; t < contourCount+2; t++)
            {
                if (t == contourCount + 1)
                    fs = new FeatureSet(GeometryType.Point);
                else
                    fs = new FeatureSet(GeometryType.Polyline);
                { 
                    var line = fs.Style.Line;
                    line.DashStyle = _context.Config.MeasuringLineStyle;
                    line.Color = _context.Config.MeasuringLineColor;
                    line.Width = _context.Config.MeasuringLineWidth;
                }

                var label = fs.Labels.Style;
                label.FrameVisible = false;
                fs.Labels.ScaleLabels = true;

                ContourFeatureSet.Add(fs);
            }
        }
        public void ChangeProjection()
        {
          //  ChooseProjectionForm cp = new ChooseProjectionForm(database, _context);
        }
        public void CreateContour()
        {
            #region CONTOURING
            if (d == null || x == null || y == null || z == null)
            {
                return;
            }
        //    if (x == null) return;
        //    if (y == null) return;
        //    if (z == null) return;
            if (ContourFeatureSet.Count() == 0) return;

            di.Hide();// hide the data table
            FeatureSet fs = ContourFeatureSet[0];
            int ret = ContBorder(ref fs, pxmin-20.0, pymin-20.0, pxmax+20.0, pymax+20.0, 10);
            af.Show();// show progress dialog
            Contour(ref ContourFeatureSet, d, x, y, z);
            fs = ContourFeatureSet[contourCount+1];
            SpotHeights(ref fs, d, x, y);
 //           ret = MaxLine(ref fs, pxmin, pymin, pxmax, pymax, maxZ, locmaxZ);
            af.Hide();// hide progress dialog
            #endregion
            #region ADDTOLAYERS
            int c = 0;
            for (c = 0; c < contourCount+2; c++)
                {
                    contourLayerHandle = _context.Map.Layers.Add(ContourFeatureSet[c]);
                    if (c == 0)
                    {
                        _context.Legend.Layers.Current.Name = "border";
                        ContourFeatureSet[c].SaveAs(contourLayerFile + "border");
                    }
                    else if (c == contourCount + 1)
                    {
                        _context.Legend.Layers.Current.Name = "spot heights";
                        ContourFeatureSet[c].SaveAs(contourLayerFile + "spot heights");
                    }
                    else
                    {
                        _context.Legend.Layers.Current.Name = "contour line" + z[c].ToString("#0.00") + "m";
                        ContourFeatureSet[c].SaveAs(contourLayerFile + z[c].ToString("#0.00") + "m");
                    }
                    _context.Map.Legend.ShowLabels = true;
                    _context.Map.Redraw();
            }
            #endregion
        }
        public void Create3DContour() 
        {
            SharpGLForm DCon = new SharpGLForm();
            DCon.Show();

        }
        int MaxLine(ref FeatureSet fs, double x1, double y1, double x2, double y2, double[] m, int[] mL)
        {
            int nc = mL.Length;
            double xS = 0.0;
            double yS = 0.0;
            double deltaY = (y2 - y1) / (nc - 1);
            for (int i = 0; i < nRows + 1; i++)
            {
        //        Console.WriteLine(" i: {0}  m: {1}  Loc:  {2}", i, m[i], mL[i]);
                int ret;
                if (i < 1)
                {
                    int iD = mL[i] + 100;
                    double iD1 = Convert.ToDouble(iD);
                    xS = iD1;
                    yS = Convert.ToDouble(i);
                    yS = yS * deltaY;
                    yS = (yS * 1.00) + 100;
                }
                else
                {
                    int iD = mL[i] + 100;
                    double iD1 = Convert.ToDouble(iD);
                    double iD2 = Convert.ToDouble(i);
                    iD2 = (iD2 * deltaY) * 1.00 + 100.0;
                    ret = AddContourSeg(ref fs, xS, yS, iD1, iD2/*, 10*/);
                    xS = iD1;
                    yS = iD2;
                }


            }
            return 12;
        }
        private int ContBorder(ref FeatureSet fs, double x1, double y1, double x2, double y2, int n)
        {
            int ret;
            ret = AddContourSeg(ref fs, x1, y1, x1, y2);
            ret = AddContourSeg(ref fs, x1, y2, x2, y2);
            ret = AddContourSeg(ref fs, x2, y2, x2, y1);
            ret = AddContourSeg(ref fs, x1, y1, x2, y1);
            return 5;
            double xdelta = (x2 - x1) / n;
            if (xdelta > 50.0)
            {
                xdelta = 50.0;
            }
            double ydelta = (y2 - y1) / n;
         //   Console.WriteLine("Grid Spacing : X:  {0}  Y: {1}", xdelta, ydelta);
            for (int j = 1; j <= 3; j++)
            {
                for (int i = 1; i <= n; i++)
                {
                    double nn = System.Convert.ToDouble(i);
                    double x3 = x1 + (xdelta * nn);
                    double y3 = y1 + (ydelta * nn);
                    ret = AddContourSeg(ref fs, x3, y1, x3, y2/*, 0*/);
                    if (j == 1)
                    {
                        ret = AddContourSeg(ref fs, x1, y3, x2, y3);
                    }

                }
                if (j == 2)
                {
                    xdelta = 5.0;
                }
                else
                {
                    xdelta = 1.0;
                }

            }
            //double offsetX = 0.0;
            //double offsetY = -20;
            string Title1 = "FFT Output for GP2 Recorder";
            double size = 2.5;
            ret = TitleOut(ref fs, 100.0, 85.0, x1, y2, 0.0, Title1, size);
            string Title2 = "CopyRight: J.M. Nichols 2012";
            double yDelta = y1 - 30;
            ret = TitleOut(ref fs, 100.0, 80.0, x1, y2, 0.0, Title2, size);
            string datePatt = @"d/M/yyyy hh:mm:ss tt";
            DateTime saveUtcNow = DateTime.UtcNow;
            string Title3 = saveUtcNow.ToString(datePatt) + "  UTC";
            ret = TitleOut(ref fs, 100.0, 75.0, x1, y2, 0.0, Title3, size);
            string Title4 = "FREQUENCY (Hertz)";
            size = 5.0;
            ret = TitleOut(ref fs, 325.0, 80, x1, y2, 0.0, Title4, size);
            string Title7 = " Test Number";
            ret = TitleOut(ref fs, 80, 200, x1, y2, 90.0, Title7, size);
            string Title8 = "Count of Data Points";
            size = 2.5;
            ret = TitleOut(ref fs, 100.0, 365.0, x1, y2, 0.0, Title8, size);

            for (int i = 0; i <= nCols; i = i + 50)
            {
                string Title5 = i.ToString();
                double iD;
                if (i == 550)
                {
                    iD = 512 + 98;

                    Title5 = "512";
                }
                else
                {
                    iD = i + 98;
                }

                size = 2.5;
                ret = TitleOut(ref fs, iD, 360, x1, y2, 0.0, Title5, size);
            }

            for (int i = 5; i <= 45; i = i + 5)
            {
                string Title5 = i.ToString();
                double iD = i + 99;
                size = 1.5;
                ret = TitleOut(ref fs, iD, 360, x1, y2, 0.0, Title5, size);
            }

            for (int j = 0; j <= 50; j = j + 5)
            {
                string Title6 = j.ToString();
                double iE = (5 * j) + 99;
                size = 2.5;
                ret = TitleOut(ref fs, 95, iE, x1, y2, 0.0, Title6, size);

            }
            for (int k = 0; k <= 50; k = k + 5)
            {
                string Title9 = k.ToString();
                double iGA = (512.0 / 50.0);
                double kk = Convert.ToDouble(k);
                double iGC = iGA * kk;
                double iG = iGC + 99.0;
                double iGR = iG + 1.0;

                size = 2.5;
                ret = TitleOut(ref fs, iG, 90, x1, y2, 0.0, Title9, size);
                ret = AddContourSeg(ref fs, iGR, 100.0, iGR, 95.0);
                ret = AddContourSeg(ref fs, iGR, 350.0, iGR, 355.0);
            }
            for (int k = 1; k <= 10; k++)
            {
                double kk = Convert.ToDouble(k);
                kk = 5.0 * kk - 2.5;
                double iGA = (512.0 / 50.0); double iGC = iGA * kk;
                double iG = iGC + 99.0;
                double iGR = iG + 1.0;
                ret = AddContourSeg(ref fs, iGR, 100.0, iGR, 95.0);

            }
            return 5;
        }
        private void Contour(ref List<FeatureSet> fs, double[,] d, double[] x, double[] y, double[] z)
        {
            double x1 = 0.0;
            double x2 = 0.0;
            double y1 = 0.0;
            double y2 = 0.0;

            var h = new double[5];
            var sh = new int[5];
            var xh = new double[5];
            var yh = new double[5];

            int ilb = d.GetLowerBound(0);
            int iub = d.GetUpperBound(0);
            int jlb = d.GetLowerBound(1);
            int jub = d.GetUpperBound(1);
            int nc = z.Length;
            af.progressBar1.Minimum = 1;
            af.progressBar1.Value = 1;
            af.progressBar1.Step = 1;
            af.progressBar1.Maximum = (jub-1) * (iub-1);
            af.progressBar1.Visible = true;
            af.labelMessage.Visible = true;

            // The indexing of im and jm should be noted as it has to start from zero
            // unlike the fortran counter part
            int[] im = { 0, 1, 1, 0 };
            int[] jm = { 0, 0, 1, 1 };

            // Note that castab is arranged differently from the FORTRAN code because
            // Fortran and C/C++ arrays are transposed of each other, in this case
            // it is more tricky as castab is in 3 dimension
            int[, ,] castab = {
                                 { { 0, 0, 8 }, { 0, 2, 5 }, { 7, 6, 9 } }, { { 0, 3, 4 }, { 1, 3, 1 }, { 4, 3, 0 } }, 
                                 { { 9, 6, 7 }, { 5, 2, 0 }, { 8, 0, 0 } }
                             };

            Func<int, int, double> xsect = (p1, p2) => (h[p2] * xh[p1] - h[p1] * xh[p2]) / (h[p2] - h[p1]);
            Func<int, int, double> ysect = (p1, p2) => (h[p2] * yh[p1] - h[p1] * yh[p2]) / (h[p2] - h[p1]);

            int t = 0;
            for (int j = jub - 1; j >= jlb; j--)
            {
                int i;
                for (i = ilb; i <= iub - 1; i++)
                {
                    double temp1 = Math.Min(d[i, j], d[i, j + 1]);
                    double temp2 = Math.Min(d[i + 1, j], d[i + 1, j + 1]);
                    double dmin = Math.Min(temp1, temp2);
                    temp1 = Math.Max(d[i, j], d[i, j + 1]);
                    temp2 = Math.Max(d[i + 1, j], d[i + 1, j + 1]);
                    double dmax = Math.Max(temp1, temp2);

                    if (dmax >= z[0] && dmin <= z[nc - 1])
                    {
                        int k;
                        for (k = 0; k < nc; k++)
                        {
                            if (z[k] >= dmin && z[k] <= dmax)
                            {
                                int m;
                                for (m = 4; m >= 0; m--)
                                {
                                    if (m > 0)
                                    {
                                        // The indexing of im and jm should be noted as it has to
                                        // start from zero
                                        h[m] = d[i + im[m - 1], j + jm[m - 1]] - z[k];
                                        xh[m] = x[i + im[m - 1]];
                                        yh[m] = y[j + jm[m - 1]];
                                    }
                                    else
                                    {
                                        h[0] = 0.25 * (h[1] + h[2] + h[3] + h[4]);
                                        xh[0] = 0.5 * (x[i] + x[i + 1]);
                                        yh[0] = 0.5 * (y[j] + y[j + 1]);
                                    }

                                    if (h[m] > 0.0)
                                    {
                                        sh[m] = 1;
                                    }
                                    else if (h[m] < 0.0)
                                    {
                                        sh[m] = -1;
                                    }
                                    else
                                    {
                                        sh[m] = 0;
                                    }
                                }

                                // Note: at this stage the relative heights of the corners and the
                                // centre are in the h array, and the corresponding coordinates are
                                // in the xh and yh arrays. The centre of the box is indexed by 0
                                // and the 4 corners by 1 to 4 as shown below.
                                // Each triangle is then indexed by the parameter m, and the 3
                                // vertices of each triangle are indexed by parameters m1,m2,and
                                // m3.
                                // It is assumed that the centre of the box is always vertex 2
                                // though this isimportant only when all 3 vertices lie exactly on
                                // the same contour level, in which case only the side of the box
                                // is drawn.
                                // vertex 4 +-------------------+ vertex 3
                                // | \               / |
                                // |   \    m-3    /   |
                                // |     \       /     |
                                // |       \   /       |
                                // |  m=2    X   m=2   |       the centre is vertex 0
                                // |       /   \       |
                                // |     /       \     |
                                // |   /    m=1    \   |
                                // | /               \ |
                                // vertex 1 +-------------------+ vertex 2
                                // Scan each triangle in the box
                                for (m = 1; m <= 4; m++)
                                {
                                    int m1 = m;
                                    int m2 = 0;
                                    int m3;
                                    if (m != 4)
                                    {
                                        m3 = m + 1;
                                    }
                                    else
                                    {
                                        m3 = 1;
                                    }

                                    int caseValue = castab[sh[m1] + 1, sh[m2] + 1, sh[m3] + 1];
                                    if (caseValue != 0)
                                    {
                                        switch (caseValue)
                                        {
                                            case 1: // Line between vertices 1 and 2
                                                x1 = xh[m1];
                                                y1 = yh[m1];
                                                x2 = xh[m2];
                                                y2 = yh[m2];
                                                break;
                                            case 2: // Line between vertices 2 and 3
                                                x1 = xh[m2];
                                                y1 = yh[m2];
                                                x2 = xh[m3];
                                                y2 = yh[m3];
                                                break;
                                            case 3: // Line between vertices 3 and 1
                                                x1 = xh[m3];
                                                y1 = yh[m3];
                                                x2 = xh[m1];
                                                y2 = yh[m1];
                                                break;
                                            case 4: // Line between vertex 1 and side 2-3
                                                x1 = xh[m1];
                                                y1 = yh[m1];
                                                x2 = xsect(m2, m3);
                                                y2 = ysect(m2, m3);
                                                break;
                                            case 5: // Line between vertex 2 and side 3-1
                                                x1 = xh[m2];
                                                y1 = yh[m2];
                                                x2 = xsect(m3, m1);
                                                y2 = ysect(m3, m1);
                                                break;
                                            case 6: // Line between vertex 3 and side 1-2
                                                x1 = xh[m3];
                                                y1 = yh[m3];
                                                x2 = xsect(m1, m2);
                                                y2 = ysect(m1, m2);
                                                break;
                                            case 7: // Line between sides 1-2 and 2-3
                                                x1 = xsect(m1, m2);
                                                y1 = ysect(m1, m2);
                                                x2 = xsect(m2, m3);
                                                y2 = ysect(m2, m3);
                                                break;
                                            case 8: // Line between sides 2-3 and 3-1
                                                x1 = xsect(m2, m3);
                                                y1 = ysect(m2, m3);
                                                x2 = xsect(m3, m1);
                                                y2 = ysect(m3, m1);
                                                break;
                                            case 9: // Line between sides 3-1 and 1-2
                                                x1 = xsect(m3, m1);
                                                y1 = ysect(m3, m1);
                                                x2 = xsect(m1, m2);
                                                y2 = ysect(m1, m2);
                                                break;
                                            default://
                                                break;
                                        }
                                        FeatureSet fs1 = fs[caseValue];
                                        AddContourSeg(ref fs1, x1, y1, x2, y2/*, z[k], k*/);
                                    }
                                }
                            }
                        }
                    }

                    int per = Convert.ToInt32(100 * Convert.ToDouble(iub * t + i) / Convert.ToDouble((iub * jub)));
                    af.Text = "Wait! Contouring in Progress ... " + per.ToString("000") + "%";
                    af.progressBar1.PerformStep();
                }
                t++;
            }
        }
        private void SpotHeights(ref FeatureSet fs, double[,] d, double[] x, double[] y)
        {
            int ilb = d.GetLowerBound(0);
            int iub = d.GetUpperBound(0);
            int jlb = d.GetLowerBound(1);
            int jub = d.GetUpperBound(1);

            int fPID = fs.Fields.Add("PointID", AttributeType.String, 12, 12);
            int fldX = fs.Fields.Add("X", AttributeType.Double, 9, 12);
            int fldY = fs.Fields.Add("Y", AttributeType.Double, 9, 12);

            string bd;
            var label = fs.Labels.Style;
            label.FrameVisible = false;
            label.FontSize = 7;
            fs.Labels.ScaleLabels = false;
            fs.Labels.Visible = _context.Config.ShapeEditorShowLabels;
        //    fs.Labels.Visible = true;
            fs.Labels.RemoveDuplicates = true;
            fs.Labels.AutoOffset = true;
            fs.Labels.OffsetX = 10;
            fs.Labels.OffsetY = 10;

            var marker = fs.Style.Marker;
            marker.FrameVisible = true;
            marker.Type = MarkerType.Vector;
            marker.Size = 6;

            for (int j = jlb; j < jub-1; j++)
                for (int i = ilb; i < iub-1; i++)
                {
                    var feature = new Geometry(GeometryType.Point);
                    var pnt = new Coordinate(x[i], y[j]);
                    feature.Points.Add(pnt);
                    fs.StartEditingTable();

                    int shpIndex = fs.Features.EditAdd(feature);
                    fs.Features[shpIndex].SetValue(fPID, i.ToString()+","+ j.ToString());
                    fs.Features[shpIndex].SetValue(fldX, (pnt.X));
                    fs.Features[shpIndex].SetValue(fldY, (pnt.Y));

                    bd = d[i, j].ToString("#0.00") + "m";
                    fs.Labels.Items.Add(bd, x[i], y[j], 0);
                }
        }

        public static int TitleOut(ref FeatureSet fs, double x1, double y1, double x2, double y2, double ang, string text, double size)
        {
            fs.Labels.Visible = true;
            fs.Labels.RemoveDuplicates = true;
            fs.Labels.Items.Add(text, x1, y1, ang);
            return 7;
        }
        private int AddContourSeg(ref FeatureSet fs, double x1, double y1, double x2, double y2)
        {

            var feature = new Geometry(GeometryType.Polyline);
            var pnt = new Coordinate(x1, y1);
            feature.Points.Add(pnt);
            pnt = new Coordinate(x2, y2);
            feature.Points.Add(pnt);
            int shpIndex = fs.Features.EditAdd(feature);
            
            return shpIndex;
        }

        #endregion
        public string[] myArray { get; set; }
    }
}






