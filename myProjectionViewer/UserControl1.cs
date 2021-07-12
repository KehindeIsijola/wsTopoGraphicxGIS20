using MW5.Projections.Services;
using System;
using System.Drawing;
using System.IO;
using System.Runtime.InteropServices;
using System.Windows.Forms;


namespace myProjectionViewer
{
    public partial class UserControl1 : UserControl
    {
        #region Local variables

        private const string BTN_ZOOM_IN = "btnZoomIn";
        private const string BTN_ZOOM_OUT = "btnZoomOut";
        private const string BTN_ZOOM_PAN = "btnPan";
        private const string BTN_SELECT = "btnSelect";
        private const string BTN_CLEAR = "btnClearExtents";
        private int hWnd = 0;
        #endregion


        #region public variables
        public const int WM_USER = 0x400;
        public const int WM_COPYDATA = 0x4A;
        public const int WM_USER_PROJECTION_DETAILS = WM_USER + 64;

        public int epsgCode;
        public String strWKT;
        public String strName;
        public String ProjectionName;
        public bool IsLocal;
        #endregion
        public UserControl1()
        {
            InitializeComponent();
#if UTILITIES
                btnFillCountryByArea.Visible = true;
#endif

            if (this.Initialize())
            {
                this.projectionMap1.ShowRedrawTime = false;
                this.projectionMap1.ShowVersionNumber = false;
                //       this.WindowState = FormWindowState.Maximized;
                this.projectionMap1.ZoomToMaxExtents();

            }
        }

        public int HWND
        {
            get
            {
                return hWnd;
            }
            set
            {
                if (value != 0)
                {
                    hWnd = value;
                }
            }
        }

        /// <summary>
        /// Checks the necessary files and initializes app
        /// </summary>
        private void UpdateStatusBar(int gcsCount, int pcsCount)
        {
            lblGCS.Text = "Coordinate Systems: " + gcsCount;this.lblGCS.Invalidate();
            lblPCS.Text = "Projections:  " + pcsCount; this.lblPCS.Invalidate();
            this.projectionTextBox1.Text = "";
        }
    #region Toolbar
    /// <summary>
    /// Handling item clicked event of toolstrip
    /// </summary>
    private void toolStrip1_ItemClicked(object sender, ToolStripItemClickedEventArgs e)
    {
        if (e.ClickedItem == null)
            return;

        ((ToolStripButton)toolStrip1.Items[BTN_ZOOM_IN]).Checked = false;
        ((ToolStripButton)toolStrip1.Items[BTN_ZOOM_OUT]).Checked = false;
        ((ToolStripButton)toolStrip1.Items[BTN_ZOOM_PAN]).Checked = false;
        ((ToolStripButton)toolStrip1.Items[BTN_SELECT]).Checked = false;

        switch (e.ClickedItem.Name.ToLower())
        {
            case "btnzoomin":
                projectionMap1.MapCursor = MW5.Api.Enums.MapCursor.ZoomIn;
                ((ToolStripButton)toolStrip1.Items[BTN_ZOOM_IN]).Checked = true;
                break;
            case "btnzoomout":
                projectionMap1.MapCursor = MW5.Api.Enums.MapCursor.ZoomOut;
                ((ToolStripButton)toolStrip1.Items[BTN_ZOOM_OUT]).Checked = true;
                break;
            case "btnpan":
                projectionMap1.MapCursor = MW5.Api.Enums.MapCursor.Pan;
                ((ToolStripButton)toolStrip1.Items[BTN_ZOOM_PAN]).Checked = true;
                break;
            case "btnselect":
                projectionMap1.MapCursor = MW5.Api.Enums.MapCursor.Selection;
                ((ToolStripButton)toolStrip1.Items[BTN_SELECT]).Checked = true;
                break;
            case "btnclearextents":
                projectionMap1.ClearBounds();
                projectionMap1.ClearCoordinateSystem();
                int gcsCount, pcsCount;
                projectionTreeView1.RefreshList(out gcsCount, out pcsCount);
                UpdateStatusBar(gcsCount, pcsCount);
                break;
            default:
                break;
        }
    }
    #endregion
    private bool Initialize()
    {
        string path = Path.GetDirectoryName(Application.ExecutablePath) + @"\Projections\";
        if (!Directory.Exists(path))
        {
            MessageBox.Show("EPSG Reference folder isn't found: " + path + Environment.NewLine + "Application is closing...");
            return false;
        }

        string[] files = Directory.GetFiles(path, "*.db3");
        if (files.Length != 1)
        {
            MessageBox.Show("A single EPSG database is expected. " + files.Length.ToString() + " databases are found." + Environment.NewLine +
                            "Path : " + path + Environment.NewLine + "Application is closing...");
            return false;
        }
        else
        {
            ProjectionDatabase pdb = new ProjectionDatabase();
            pdb.ReadFromExecutablePath(Application.ExecutablePath);
            this.projectionTreeView1.Initialize(pdb,null);
            int gcsCount, pcsCount;
            this.projectionTreeView1.RefreshList(out gcsCount, out pcsCount);
            this.UpdateStatusBar(gcsCount, pcsCount);
        }

        projectionMap1.LoadStateFromExeName(Application.ExecutablePath);
        return true;
    }
    private void ProjectionTreeView1_CoordinateSystemSelected(object sender, MW5.Projections.Controls.CoordinateSystemEventArgs e)
        {
            int cs = e.CoordinateSystem.Code;

            if (cs == 0)
                return;
            epsgCode = cs;
            this.lblEpsgCode.Text = "EPSG Code:" + cs.ToString(); this.lblEpsgCode.Invalidate();

            this.projectionTextBox1.SelectAll();
            this.projectionTextBox1.SelectionColor = Color.Black;
           MapWinGIS.IGeoProjection proj = new MapWinGIS.GeoProjection();

            if (proj.ImportFromEPSG(cs))
            {
                strWKT = proj.ExportToWKT();
                this.projectionTextBox1.ShowProjection(strWKT);
                proj.WriteToFile("projectionText.proj");

                IsLocal = proj.IsLocal;
                strName = proj.Name;
                ProjectionName = proj.ProjectionName;
            }
            else
            {
                MessageBox.Show("Failed to intitialize GEOProj");
            }

            if (hWnd != 0)
            {
                NativeMethods.SendMessage(hWnd, WM_USER_PROJECTION_DETAILS, epsgCode, (int)epsgCode);
            }
            projectionMap1.DrawCoordinateSystem(e.CoordinateSystem);
        }

    private void ProjectionMap1_SelectBoxFinal(object sender, MW5.Api.Events.SelectBoxFinalEventArgs e)
        {
            MW5.Projections.Controls.ProjectionMap pm = (MW5.Projections.Controls.ProjectionMap)sender;
            if(!pm.IsCustomSelectionMode)
          //  if (projectionMap1 != MapWinGIS.tkCursorMode.cmSelection)
                return;

            // converting projected coordinates
            double xMax, xMin, yMax, yMin;
            xMax = xMin = yMin = yMax = 0.0;
            projectionMap1.PixelToProj(e.Bounds.Left, e.Bounds.Bottom, out xMin, out yMin);
            projectionMap1.PixelToProj(e.Bounds.Right, e.Bounds.Top, out xMax, out yMax);
            

            int gcsCount, pcsCount;

            projectionTreeView1.RefreshList(new MW5.Projections.BL.BoundingBox(xMin, yMin, xMax, yMax), out gcsCount, out pcsCount);
            pm.DrawSelectedBounds(new MW5.Api.Concrete.Envelope(xMin, xMax, yMin, yMax));

            UpdateStatusBar(gcsCount, pcsCount);
        }

    private void ProjectionMap1_MouseMove(object sender, MouseEventArgs e)
        {
            double x = 0.0, y = 0.0;
            projectionMap1.PixelToProj((double)e.X, (double)e.Y, out x, out y);

            string format = "#.000";
            string sx = (x < -180.000) ? "<180.0" : (x > 180.0) ? ">180.0" : x.ToString(format);
            string sy = (y < -90.0) ? "<90.0" : (y > 90.0) ? ">90.0" : y.ToString(format);
            this.lblPosition.Text = string.Format("X={0}; Y={1}", sx, sy);
            this.lblPosition.Invalidate();

        }

        #region Utilities
        /// <summary>
        /// Fills country by field table in EPSG database
        /// </summary>
        /// <param name="sender"></param>
        /// <param name="e"></param>
        private void btnFillCountryByArea_Click(object sender, EventArgs e)
        {
            OpenFileDialog dlg = new OpenFileDialog();
            dlg.Filter = "MS Access (*.mdb)|*.mdb";
            if (dlg.ShowDialog() == DialogResult.OK)
            {
                ProjectionDatabase pd = new ProjectionDatabase();
                pd.FillCountryByArea(dlg.FileName);
            }
        }
        #endregion

        private void BtnOk_Click(object sender, EventArgs e)
        {
            if (hWnd != 0)
            {
                NativeMethods.SendMessage(hWnd, WM_USER_PROJECTION_DETAILS, epsgCode, (int)1);
            }
        }

        private void BtnCancel_Click(object sender, EventArgs e)
        {
            ;
        }
        
        // internal static class MessageHelper
        internal static class NativeMethods
        {
            [DllImport("User32.dll", EntryPoint = "SendMessage")]
            public static extern int SendMessage(int hWnd, int Msg, int wParam, int lParam);
        }

    }

}
