// EPSG Reference: a tool for visualization of EPSG coordinate system database
// Author: Sergei Leschinski

// additional operations not intended for end users will be avialable
//#define UTILITIES

namespace EPSG_Reference
{
    using System;
    using System.Drawing;
    using System.Windows.Forms;
    using System.IO;
    using MapWindow.Controls.Projections;
    using System.Runtime.InteropServices;

    public partial class frmMain : Form
    {
        #region Local variables

        

        private const string BTN_ZOOM_IN = "btnZoomIn";
        private const string BTN_ZOOM_OUT = "btnZoomOut";
        private const string BTN_ZOOM_PAN  = "btnPan";
        private const string BTN_SELECT = "btnSelect";
        private const string BTN_CLEAR = "btnClearExtents";
        #endregion


        #region public variables
        public int epsgCode;
        #endregion

        #region Initialization
        /// <summary>
        /// Creates as new instance of frmMain class
        /// </summary>
        public frmMain()
        {
            InitializeComponent();

            #if UTILITIES
                btnFillCountryByArea.Visible = true;
            #endif

            if (this.Initialize())
            {
                this.axMap1.ShowRedrawTime = false;
                this.axMap1.ShowVersionNumber = false;
                this.axMap1.MapResizeBehavior = MapWinGIS.tkResizeBehavior.rbClassic;
                this.axMap1.MouseMoveEvent += new AxMapWinGIS._DMapEvents_MouseMoveEventHandler(axMap1_MouseMoveEvent);
                this.axMap1.SelectBoxFinal += new AxMapWinGIS._DMapEvents_SelectBoxFinalEventHandler(axMap1_SelectBoxFinal);
                this.WindowState = FormWindowState.Normal;
                this.axMap1.ZoomToMaxExtents();
                
            }
        }

        /// <summary>
        /// Checks the necessary files and initializes app
        /// </summary>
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
                this.projectionTreeView1.Initialize(files[0], null);
                int gcsCount, pcsCount;
                this.projectionTreeView1.RefreshList(out gcsCount,out pcsCount);
                this.UpdateStatusBar(gcsCount, pcsCount);
            }

            axMap1.LoadStateFromExeName(Application.ExecutablePath);
            return true;
        }
        #endregion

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
                    axMap1.CursorMode = MapWinGIS.tkCursorMode.cmZoomIn;
                    ((ToolStripButton)toolStrip1.Items[BTN_ZOOM_IN]).Checked = true;
                    break;
                case "btnzoomout":
                    axMap1.CursorMode = MapWinGIS.tkCursorMode.cmZoomOut;
                    ((ToolStripButton)toolStrip1.Items[BTN_ZOOM_OUT]).Checked = true;
                    break;
                case "btnpan":
                    axMap1.CursorMode = MapWinGIS.tkCursorMode.cmPan;
                    ((ToolStripButton)toolStrip1.Items[BTN_ZOOM_PAN]).Checked = true;
                    break;
                case "btnselect":
                    axMap1.CursorMode = MapWinGIS.tkCursorMode.cmSelection;
                    ((ToolStripButton)toolStrip1.Items[BTN_SELECT]).Checked = true;
                    break;
                case "btnclearextents":
                    axMap1.ClearBounds();
                    axMap1.ClearCoordinateSystem();
                    int gcsCount, pcsCount;
                    projectionTreeView1.RefreshList(out gcsCount, out pcsCount);
                    UpdateStatusBar(gcsCount, pcsCount);
                    break;
                default:
                    break;
            }
        }
        #endregion

        /// <summary>
        /// Updates status bar with information about the number of selected CS
        /// </summary>
        private void UpdateStatusBar(int gcsCount, int pcsCount)
        {
            lblGCS.Text = "Coordinate Systems: " + gcsCount;
            lblPCS.Text = "Projections:  " + pcsCount;
            this.textBox1.Text = "";
        }

        #region Map Events
        /// <summary>
        /// Chooses extents to show in tree view
        /// </summary>
        private void axMap1_SelectBoxFinal(object sender, AxMapWinGIS._DMapEvents_SelectBoxFinalEvent e)
        {
            if (axMap1.CursorMode != MapWinGIS.tkCursorMode.cmSelection)
                return;
            
            // converting projected coordinates
            double xMax, xMin, yMax, yMin;
            xMax = xMin = yMin = yMax = 0.0;
            axMap1.PixelToProj(e.left, e.bottom, ref xMin, ref yMin);
            axMap1.PixelToProj(e.right, e.top, ref xMax, ref yMax);

            
            MapWinGIS.Extents ext = new MapWinGIS.Extents();
            ext.SetBounds(xMin, yMin, 0.0, xMax, yMax, 0.0);
            
            int gcsCount, pcsCount;
            
            projectionTreeView1.RefreshList(new BoundingBox(xMin, xMax, yMin, yMax), out gcsCount, out pcsCount);

            axMap1.DrawSelectedBounds(ext);

            UpdateStatusBar(gcsCount, pcsCount);
        }

        /// <summary>
        /// Shows cursor position in projected coordinates
        /// </summary>
        private void axMap1_MouseMoveEvent(object sender, AxMapWinGIS._DMapEvents_MouseMoveEvent e)
        {
            double x = 0.0, y = 0.0;
            axMap1.PixelToProj((double)e.x, (double)e.y, ref x, ref y);

            string format = "#.000";
            string sx = (x < -180.000) ? "<180.0" : (x > 180.0) ? ">180.0" : x.ToString(format);
            string sy = (y < -90.0) ? "<90.0" : (y > 90.0) ? ">90.0" : y.ToString(format);
            this.lblPosition.Text = string.Format("X={0}; Y={1}", sx, sy);
        }
        #endregion

        #region TreeView Events
        /// <summary>
        /// Showing selection coordinate system
        /// </summary>
        /// <param name="cs"></param>
        private void projectionTreeView1_CoordinateSystemSelected(Territory cs)
        {
            if (cs == null)
                return;
            epsgCode = cs.Code;

            this.textBox1.SelectAll();
            this.textBox1.SelectionColor = Color.Black;

            string s;
            MapWinGIS.GeoProjection proj = new MapWinGIS.GeoProjection();
            if (proj.ImportFromEPSG(cs.Code))
            {
                this.textBox1.ShowProjection(proj.ExportToWKT());
                proj.WriteToFile("projectionText.proj");
            }
            else
            {
                s = "Failed to intitialize GEOProj";
            }
            


            axMap1.DrawCoordinateSystem(cs);
        }

        
        #endregion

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

        private void btnOk_Click(object sender, EventArgs e)
        {
            Int32 hWnd = MessageHelper.FindWindow("", "TopoGraphicxGIS1 - TopoGraphicxGIS");
            
            if (hWnd != 0)
            {
                int wParam = 800;
                MessageHelper.sendWindowsStringMessage(hWnd, wParam, epsgCode.ToString());
            }

        }

        private void btnCancel_Click(object sender, EventArgs e)
        {
            Close();

        }

    }

    public class MessageHelper
        {
        [DllImport("User32.dll")]
        private static extern int RegisterWindowMessage(string lpString);
    
        [DllImport("User32.dll", EntryPoint = "FindWindow")]
        public static extern Int32 FindWindow(String lpClassName, String lpWindowName);
    
        //For use with WM_COPYDATA and COPYDATASTRUCT
        [DllImport("User32.dll", EntryPoint = "SendMessage")]
        public static extern int SendMessage(int hWnd, int Msg, int wParam, ref COPYDATASTRUCT lParam);
    
        //For use with WM_COPYDATA and COPYDATASTRUCT
        [DllImport("User32.dll", EntryPoint = "PostMessage")]
        public static extern int PostMessage(int hWnd, int Msg, int wParam, ref COPYDATASTRUCT lParam);
    
        [DllImport("User32.dll", EntryPoint = "SendMessage")]
        public static extern int SendMessage(int hWnd, int Msg, int wParam, int lParam);
    
        [DllImport("User32.dll", EntryPoint = "PostMessage")]
        public static extern int PostMessage(int hWnd, int Msg, int wParam, int lParam);
    
        [DllImport("User32.dll", EntryPoint = "SetForegroundWindow")]
        public static extern bool SetForegroundWindow(int hWnd);
    
        public const int WM_USER = 0x400;
        public const int WM_COPYDATA = 0x4A;
    
        //Used for WM_COPYDATA for string messages
        public struct COPYDATASTRUCT
        {
            public IntPtr dwData;
            public int cbData;
            [MarshalAs(UnmanagedType.LPStr)]
            public string lpData;
        }
    
        public bool bringAppToFront(int hWnd)
        {
            return SetForegroundWindow(hWnd);
        }
    
        public static int sendWindowsStringMessage(int hWnd, int wParam, string msg)
        {
            int result = 0;
        
            if (hWnd > 0)
            {
                byte[] sarr = System.Text.Encoding.Default.GetBytes(msg);
                int len = sarr.Length;
                COPYDATASTRUCT cds;
                cds.dwData = (IntPtr)800;
                cds.lpData = msg;
                cds.cbData = len + 1;
                result = SendMessage(hWnd, WM_COPYDATA, wParam, ref cds);
            }
        
            return result;
        }
    
        public int sendWindowsMessage(int hWnd, int Msg, int wParam, int lParam)
        {
            int result = 0;
        
            if (hWnd > 0)
            {
                result = SendMessage(hWnd, Msg, wParam, lParam);
            }
        
            return result;
        }
    
    public int getWindowId(string className, string windowName)
    {
        return FindWindow(className, windowName);
    }
}
}
