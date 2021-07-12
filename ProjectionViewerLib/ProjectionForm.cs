using MW5.Projections.Services;
using System;
using System.Drawing;
using System.Runtime.InteropServices;
using System.Windows.Forms;

namespace ProjectionViewer
{
    public partial class ProjectionForm : Form
    {
        #region Local variables

        public const int WM_USER = 0x400;
        public const int WM_COPYDATA = 0x4A;
        public const int WM_USER_PROJECTION_DETAILS = WM_USER + 64;
        public Int32 hWnd = 0;

        private const string BTN_ZOOM_IN = "btnZoomIn";
        private const string BTN_ZOOM_OUT = "btnZoomOut";
        private const string BTN_ZOOM_PAN = "btnPan";
        private const string BTN_SELECT = "btnSelect";
        private const string BTN_CLEAR = "btnClearExtents";
        #endregion


        #region public variables

        public int epsgCode;
        public String strWKT;
        public String strName;
        public String ProjectionName;
        public bool IsLocal;


        #endregion

        public ProjectionForm()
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

        /// <summary>
        /// Checks the necessary files and initializes app
        /// </summary>
        private void UpdateStatusBar(int gcsCount, int pcsCount)
        {
            lblGCS.Text = "Coordinate Systems: " + gcsCount; this.lblGCS.Invalidate();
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
            string path = System.IO.Path.GetDirectoryName(Application.ExecutablePath) + @"\Projections\";
            if (!System.IO.Directory.Exists(path))
            {
                MessageBox.Show("EPSG Reference folder isn't found: " + path + Environment.NewLine + "Application is closing...");
                return false;
            }

            string[] files = System.IO.Directory.GetFiles(path, "*.db3");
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
                projectionTreeView1.Initialize(pdb, null);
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

                if (hWnd != 0)
                {
                    NativeMethods.SendMessage(hWnd, WM_USER_PROJECTION_DETAILS, epsgCode, (int)0);
                }


            }
            else
            {
                MessageBox.Show("Failed to intitialize GEOProj");
            }

            projectionMap1.DrawCoordinateSystem(e.CoordinateSystem);
        }

        private void ProjectionMap1_SelectBoxFinal(object sender, MW5.Api.Events.SelectBoxFinalEventArgs e)
        {
            MW5.Projections.Controls.ProjectionMap pm = (MW5.Projections.Controls.ProjectionMap)sender;
            if (!pm.IsCustomSelectionMode)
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

            Close();
        }

        private void BtnCancel_Click(object sender, EventArgs e)
        {
            Close();
        }
    }
   // internal static class MessageHelper
    internal static class  NativeMethods
    {
        [DllImport("User32.dll", EntryPoint = "SendMessage")]
         public static extern int SendMessage(int hWnd, int Msg, int wParam, int lParam);
        /*
      [DllImport("User32.dll", CharSet = CharSet.Unicode )]
        private static extern int RegisterWindowMessage(string lpString);

        [DllImport("User32.dll", EntryPoint = "FindWindow", CharSet = CharSet.Unicode)]
        public static extern Int32 FindWindowEx(String lpClassName, String lpWindowName);

        //For use with WM_COPYDATA and COPYDATASTRUCT
        [DllImport("User32.dll", EntryPoint = "SendMessage", CharSet = CharSet.Unicode)]
        private static extern int SendMessage(int hWnd, int Msg, int wParam, ref COPYDATASTRUCT lParam);

        //For use with WM_COPYDATA and COPYDATASTRUCT
        [DllImport("User32.dll", EntryPoint = "PostMessage", CharSet = CharSet.Unicode)]
        private static extern int PostMessage(int hWnd, int Msg, int wParam, ref COPYDATASTRUCT lParam);


        [DllImport("User32.dll", EntryPoint = "PostMessage", CharSet = CharSet.Unicode)]
        public static extern int PostMessage(int hWnd, int Msg, int wParam, int lParam);

        [DllImport("User32.dll", EntryPoint = "SetForegroundWindow", CharSet = CharSet.Unicode)]
        public static extern bool SetForegroundWindow(int hWnd);
        
        public const int WM_USER = 0x400;
        public const int WM_COPYDATA = 0x4A;

        //Used for WM_COPYDATA for string messages
        private struct COPYDATASTRUCT
        {
            public IntPtr dwData;
            public int cbData;
            [MarshalAs(UnmanagedType.LPWStr)]
            public string lpData;
        }
/*
        public bool bringAppToFront(int hWnd)
        {
            return SetForegroundWindow(hWnd);
        }
        public static int SendWindowsStringMessage(int hWnd, int wParam, string msg)
        {
            int result = 0;

            if (hWnd > 0)
            {
                byte[] sarr = System.Text.Encoding.Default.GetBytes(msg);
                int len = sarr.Length;
                COPYDATASTRUCT cds;
                cds.dwData = (IntPtr)100;
                cds.lpData = msg;
                cds.cbData = len + 1;
                result = SendMessage(hWnd, WM_COPYDATA, wParam, ref cds);
            }

            return result;
        }

        public int SendWindowsMessage(int hWnd, int Msg, int wParam, int lParam)
        {
            int result = 0;

            if (hWnd > 0)
            {
                result = SendMessage(hWnd, Msg, wParam, lParam);
            }

            return result;
        }
/*
        public int GetWindowId(string className, string windowName)
        {
            return FindWindowEx(className, windowName);
        }
        */
    }
}
