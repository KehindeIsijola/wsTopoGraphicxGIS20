using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

using System.IO;
using System.Collections;
using System.Diagnostics;
using MW5.Projections.BL;
using MW5.Projections.Services;

// EPSG Reference: a tool for visualization of EPSG coordinate system database
// Author: Sergei Leschinski

// additional operations not intended for end users will be avialable
//#define UTILITIES

namespace EPSG_Reference
{
  //  public partial class ChooseProjection : Form
    public partial class UserControl1 : UserControl
    {

        #region Public variables
        public string epsgCode;
        public string WKT;
        #endregion

        #region Local variables



        private const string BTN_ZOOM_IN = "btnZoomIn";
        private const string BTN_ZOOM_OUT = "btnZoomOut";
        private const string BTN_ZOOM_PAN = "btnPan";
        private const string BTN_SELECT = "btnSelect";
        private const string BTN_CLEAR = "btnClearExtents";

        private ProjectionDatabase database;

        #endregion
        
        public UserControl1()
        {
            InitializeComponent();
#if UTILITIES
                btnFillCountryByArea.Visible = true;
#endif

            if (this.Initialize())
            {
                axMap1.ShowRedrawTime = false;
                axMap1.ShowVersionNumber = false;
        //        axMap1.MapResizeBehavior = MapWinGIS.tkResizeBehavior.rbClassic;
        //        axMap1.MouseMoveEvent += new AxMapWinGIS._DMapEvents_MouseMoveEventHandler(axMap1_MouseMoveEvent);
        //        axMap1.SelectBoxFinal += new AxMapWinGIS._DMapEvents_SelectBoxFinalEventHandler(axMap1_SelectBoxFinal);
        //        this.WindowState = FormWindowState.Maximized;
                axMap1.ZoomToMaxExtents();

            }
        }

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
                try
                {
                    database = new ProjectionDatabase();
                }
                catch (Exception ex)
                {
                    MessageBox.Show(ex.Message);
                    return false;
                }

  //              this.projectionTreeView1.Initialize(files[0], null);
                this.projectionTreeView1.Initialize(database, null);
                int gcsCount, pcsCount;
                this.projectionTreeView1.RefreshList(out gcsCount, out pcsCount);
                this.UpdateStatusBar(gcsCount, pcsCount);
                //EpsgDatabase db = new EpsgDatabase(files[0]);
            }

            axMap1.LoadStateFromExeName(Application.ExecutablePath);
            return true;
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
                    axMap1.MapCursor = MW5.Api.Enums.MapCursor.ZoomIn;
                    ((ToolStripButton)toolStrip1.Items[BTN_ZOOM_IN]).Checked = true;
                    break;
                case "btnzoomout":
                    axMap1.MapCursor = MW5.Api.Enums.MapCursor.ZoomOut;
                    ((ToolStripButton)toolStrip1.Items[BTN_ZOOM_OUT]).Checked = true;
                    break;
                case "btnpan":
                    axMap1.MapCursor = MW5.Api.Enums.MapCursor.Pan;
                    ((ToolStripButton)toolStrip1.Items[BTN_ZOOM_PAN]).Checked = true;
                    break;
                case "btnselect":
                    axMap1.MapCursor = MW5.Api.Enums.MapCursor.Selection;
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
        #region Map Events
        /// <summary>
        /// Chooses extents to show in tree view
        /// </summary>
        private void axMap1_MouseMove(object sender, MouseEventArgs e)
        {

            double x = 0.0, y = 0.0;
            axMap1.PixelToProj((double)e.X, (double)e.Y, out x, out y);

            string format = "#.000";
            string sx = (x < -180.000) ? "<180.0" : (x > 180.0) ? ">180.0" : x.ToString(format);
            string sy = (y < -90.0) ? "<90.0" : (y > 90.0) ? ">90.0" : y.ToString(format);
            this.lblPosition.Text = string.Format("X={0}; Y={1}", sx, sy);

        }

        private void axMap1_SelectBoxFinal(object sender, MW5.Api.Events.SelectBoxFinalEventArgs e)
        {

            if (axMap1.MapCursor == MW5.Api.Enums.MapCursor.Selection)
                return;

            // converting projected coordinates
            double xMax, xMin, yMax, yMin;
            xMax = xMin = yMin = yMax = 0.0;
            axMap1.PixelToProj(e.Bounds.Left, e.Bounds.Bottom, out xMin, out yMin);
            axMap1.PixelToProj(e.Bounds.Right, e.Bounds.Top, out xMax, out yMax);

            MW5.Api.Concrete.Envelope env = new MW5.Api.Concrete.Envelope(xMin, xMax, yMin, yMax);

        //    MapWinGIS.Extents ext = new MapWinGIS.Extents();
        //    ext.SetBounds(xMin, yMin, 0.0, xMax, yMax, 0.0);
            
            int gcsCount, pcsCount;

            projectionTreeView1.RefreshList(new BoundingBox(xMin, xMax, yMin, yMax), out gcsCount, out pcsCount);

            axMap1.DrawSelectedBounds(env);

            UpdateStatusBar(gcsCount, pcsCount);
        }

        /// <summary>
        /// Shows cursor position in projected coordinates
        /// </summary>
        #endregion

        #region TreeView Events
        /// <summary>
        /// Showing selection coordinate system
        /// </summary>
        /// <param name="cs"></param>
        private void projectionTreeView1_CoordinateSystemSelected(object sender, MW5.Projections.Controls.CoordinateSystemEventArgs e)
        {
            if (e.CoordinateSystem == null)
                return;
            this.textBox1.SelectAll();
            this.textBox1.SelectionColor = Color.Black;
            
            MapWinGIS.GeoProjection proj = new MapWinGIS.GeoProjection();
            if (proj.ImportFromEPSG(e.CoordinateSystem.Code))
            {
                this.textBox1.ShowProjection(proj.ExportToWKT());
                proj.WriteToFile("projectionText.proj");
            }
            else
            {
               string s = "";
               s = "Failed to intitialize GEOProj";
            }



            axMap1.DrawCoordinateSystem(e.CoordinateSystem);
        }


        #endregion

        private void BtnOk_Click(object sender, EventArgs e)
        {

        }

        private void BtnCancel_Click(object sender, EventArgs e)
        {

        }
    }
}
