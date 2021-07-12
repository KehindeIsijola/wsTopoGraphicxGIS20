//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from MapWindow.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/25/2008 9:37:01 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Windows.Forms;
using MapWindow.Components;
using MapWindow.Data;
using MapWindow.Drawing;
using MapWindow.Geometries;
using MapWindow.Main;
using MapWindow.Serialization;
using Point=System.Drawing.Point;

namespace MapWindow.Map
{
    [ToolboxBitmap(@"Map2D.ico")]
    public partial class Map : UserControl, IMap
    {
        #region Events

        /// <summary>
        /// Occurs after the map refreshes the image
        /// </summary>
        public event EventHandler FinishedRefresh;

        /// <summary>
        /// Occurs after a resize event
        /// </summary>
        public event EventHandler Resized;

        /// <summary>
        /// Public event advertising the mouse movement
        /// </summary>
        public event EventHandler<GeoMouseArgs> GeoMouseMove;

        /// <summary>
        /// Occurs when the selection changes on this layer.
        /// </summary>
        public event EventHandler<FeatureLayerSelectionEventArgs> SelectionChanging;

        /// <summary>
        /// Occurs after the selection has changed for all the layers
        /// </summary>
        public event EventHandler SelectionChanged;


        #endregion

        #region Private Variables


        private IMapFrame _geoMapFrame;

        //private Timer _resizeTimer;  
        private bool _resizing;
        private ILegend _legend;
        private bool _collisionDetection;
        private Dictionary<string, IMapFunction> _basicFunctions;
        private IProgressHandler _progressHandler;
        private ToolModes _geoToolMode;
        private bool _collectAfterDraw;
      
        #endregion

        #region Constructors

        /// <summary>
        /// Creates a new instance of a map component that can be dropped on a form.
        /// </summary>
        public Map()
        {
            InitializeComponent();
            Configure();
        }

        /// <summary>
        /// Handles the resizing in the case where the map uses docking, and therefore
        /// needs to be updated whenever the form changes size.
        /// </summary>
        /// <param name="e"></param>
        protected override void OnLoad(EventArgs e)
        {
            if (ParentForm != null)
            {
                ParentForm.ResizeEnd += ParentForm_ResizeEnd;
            }
        }


        private void ParentForm_ResizeEnd(object sender, EventArgs e)
        {
            if (MapFrame != null)
            {
                MapFrame.ResetExtents();
            }
        }


        private void Configure()
        {
            MapFrame = new MapFrame(this, new Envelope(-180, 180, -90, 90));


            _resizing = false;

            _basicFunctions = new Dictionary<string, IMapFunction>
                                  {
                                      {"Pan", new PanFunction(this)},
                                      {"Zoom", new ZoomFunction(this)}
                                  };
            SelectFunction s = new SelectFunction(this);
            _basicFunctions.Add("Select", s);
            _basicFunctions.Add("ClickZoom", new ClickZoomFunction(this));
            _basicFunctions.Add("LabelSelect", new LabelSelectFunction(this));
            _basicFunctions.Add("Info", new IdentifyFunction(this));
            _collisionDetection = false;
            CursorMode = ToolModes.Pan;

        }

        private void GeoMapFrameItemChanged(object sender, EventArgs e)
        {

            Invalidate();
        }

        private void GeoMapFrameUpdateMap(object sender, EventArgs e)
        {
            Invalidate();
        }

        private void GeoMapFrameScreenUpdated(object sender, EventArgs e)
        {
            Invalidate();
        }

        #endregion

        #region Methods

        

        /// <summary>
        /// Removes any members from existing in the selected state
        /// </summary>
        public bool ClearSelection(out IEnvelope affectedArea)
        {
            affectedArea = new Envelope();
            if (MapFrame == null) return false;
            return MapFrame.ClearSelection(out affectedArea);
        }

        /// <summary>
        /// Adds any members found in the specified region to the selected state as long as SelectionEnabled is set to true.
        /// </summary>
        /// <param name="tolerant">The geographic region where selection occurs</param>
        /// <param name="mode">The selection mode</param>
        /// <param name="affectedArea">The envelope affected area</param>
        /// <returns>Boolean, true if any members were added to the selection</returns>
        public bool Select(IEnvelope tolerant, IEnvelope strict, SelectionModes mode, out IEnvelope affectedArea)
        {
            affectedArea = new Envelope();
            if (MapFrame == null) return false;
            return MapFrame.Select(tolerant, strict, mode, out affectedArea);

        }

        /// <summary>
        /// Inverts the selected state of any members in the specified region.
        /// </summary>
        /// <param name="region">The geographic region to invert the selected state of members</param>
        /// <param name="mode">The selection mode determining how to test for intersection</param>
        /// <param name="affectedArea">The geographic region encapsulating the changed members</param>
        /// <returns>boolean, true if members were changed by the selection process.</returns>
        public bool InvertSelection(IEnvelope tolerant, IEnvelope strict, SelectionModes mode, out IEnvelope affectedArea)
        {
            affectedArea = new Envelope();
            if (MapFrame == null) return false;
            return MapFrame.InvertSelection(tolerant, strict, mode, out affectedArea);

        }

        /// <summary>
        /// Adds any members found in the specified region to the selected state as long as SelectionEnabled is set to true.
        /// </summary>
        /// <param name="tolerant">The geographic region where selection occurs</param>
        /// <param name="mode">The selection mode</param>
        /// <param name="affectedArea">The envelope affected area</param>
        /// <returns>Boolean, true if any members were added to the selection</returns>
        public bool UnSelect(IEnvelope tolerant, IEnvelope strict, SelectionModes mode, out IEnvelope affectedArea)
        {
            affectedArea = new Envelope();
            if (MapFrame == null) return false;
            return MapFrame.UnSelect(tolerant, strict, mode, out affectedArea);

        }

        /// <summary>
        /// Opens a new layer and automatically adds it to the map.
        /// </summary>
        public virtual void OpenLayer()
        {
            List<IDataSet> sets = DataManager.DefaultDataManager.OpenFiles();
            if (sets == null || sets.Count == 0) return;
            foreach (IDataSet set in sets)
            {
                if (set == null) return;

                IFeatureSet fs = set as IFeatureSet;
                if (fs != null)
                {
                    Layers.Add(fs);
                    continue;
                }
                IImageData id = set as IImageData;
                if (id != null)
                {
                    Layers.Add(id);
                    continue;
                }
                IRaster r = set as IRaster;
                if (r != null)
                {
                    Layers.Add(r);
                    Extents = r.Bounds.Envelope;
                    continue;
                }

            }
            


        }

        /// <summary>
        /// Instead of using the usual buffers, this bypasses any buffering and instructs the layers
        /// to draw directly to the specified target rectangle on the graphics object.  This is useful
        /// for doing vector drawing on much larger pages.  The result will be centered in the
        /// specified target rectangle bounds.
        /// </summary>
        /// <param name="device">The graphics device to print to</param>
        /// <param name="targetRectangle">the rectangle where the map content should be drawn.</param>
        public void Print(Graphics device, Rectangle targetRectangle)
        {
            MapFrame.Print(device, targetRectangle);
        }

        /// <summary>
        /// Instead of using the usual buffers, this bypasses any buffering and instructs the layers
        /// to draw directly to the specified target rectangle on the graphics object.  This is useful
        /// for doing vector drawing on much larger pages.  The result will be centered in the
        /// specified target rectangle bounds.
        /// </summary>
        /// <param name="device">The graphics device to print to</param>
        /// <param name="targetRectangle">the rectangle where the map content should be drawn.</param>
        /// <param name="targetEnvelope">the extents to print in the target rectangle</param>
        public void Print(Graphics device, Rectangle targetRectangle, IEnvelope targetEnvelope)
        {
            MapFrame.Print(device, targetRectangle, targetEnvelope);
        }

        /// <summary>
        /// This can be called any time, and is currently being used to capture
        /// the end of a resize event when the actual data should be updated.
        /// </summary>
        public virtual void ResetBuffer()
        {
            _geoMapFrame.ResetBuffer();
        }

        /// <summary>
        /// I think this is temporary
        /// </summary>
        public virtual void SaveLayer()
        {
            MapPointLayer gp = _geoMapFrame.Layers[0] as MapPointLayer;
            if (gp == null)
            {
                MessageBox.Show("Ensure that the top layer is the point layer you wish to save.");
                return;
            }

            SaveFileDialog sfd = new SaveFileDialog();
            sfd.Filter = "Shapefiles (*.shp)|*.shp";
            if (sfd.ShowDialog(this) != DialogResult.OK) return;

            gp.DataSet.SaveAs(sfd.FileName, false);
        }

        /// <summary>
        /// Instructs the map to change the perspective to include the entire drawing content, and
        /// in the case of 3D maps, changes the perspective to look from directly overhead.
        /// </summary>
        public void ZoomToMaxExtent()
        {
            Extents = Envelope;
        }

        #endregion

        #region Properties

        /// <summary>
        /// Gets or sets a boolean indicating whether or not the sel
        /// </summary>
        public bool SelectionEnabled
        {
            get 
            {
                if (MapFrame == null) return false;
                return MapFrame.SelectionEnabled;
            }
            set 
            {
                if (MapFrame == null) return;
                MapFrame.SelectionEnabled = value;

            }
        }

        /// <summary>
        /// Gets or sets a boolean that indicates whether the Garbage collector should collect after drawing.
        /// This can be disabled for fast-action panning, but should normally be enabled.
        /// </summary>
        public bool CollectAfterDraw
        {
            get { return _collectAfterDraw; }
            set { _collectAfterDraw = value; }
        }

        /// <summary>
        /// Gets or sets the dictionary of tools built into this project
        /// </summary>
        [Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility.Hidden)]
        public Dictionary<string, IMapFunction> MapTools
        {
            get { return _basicFunctions; }
            set { _basicFunctions = value; }
        }


        /// <summary>
        /// Gets or sets the current tool mode.  This rapidly enables or disables specific tools to give
        /// a combination of functionality.  Selecting None will disable all the tools, which can be
        /// enabled manually by enabling the specific tool in the GeoTools dictionary.
        /// </summary>
        public ToolModes CursorMode
        {
            get { return _geoToolMode; }
            set
            {
                _geoToolMode = value;
                switch (_geoToolMode)
                {
                    case ToolModes.Info:
                        Cursor = Cursors.Cross;
                        break;
                    case ToolModes.Label:
                        Cursor = Cursors.IBeam;
                        break;
                    case ToolModes.None:
                        Cursor = Cursors.Arrow;
                        break;
                    case ToolModes.Pan:
                        Cursor = Cursors.SizeAll;
                        break;
                    case ToolModes.Select:
                        Cursor = Cursors.Hand;
                        break;
                    case ToolModes.Zoom:
                        Cursor = Cursors.Arrow;
                        break;
                }
                foreach (IMapFunction gt in MapTools.Values)
                {
                    gt.Deactivate();
                    if (_geoToolMode == ToolModes.None) continue;
                    ZoomFunction zf = gt as ZoomFunction;
                    if (zf != null)
                    {
                        zf.Activate();
                        continue;
                    }
                    if (_geoToolMode == ToolModes.Pan)
                    {
                        PanFunction pf = gt as PanFunction;
                        if (pf != null)
                        {
                            pf.Activate();
                            continue;
                        }
                    }
                    if (_geoToolMode == ToolModes.Info)
                    {
                        IdentifyFunction idF = gt as IdentifyFunction;
                        if (idF != null)
                        {
                            idF.Activate();
                            continue;
                        }
                    }
                    if (_geoToolMode == ToolModes.Select)
                    {
                        SelectFunction sf = gt as SelectFunction;
                        if (sf != null)
                        {
                            sf.Activate();
                            continue;
                        }
                    }
                    if (_geoToolMode == ToolModes.Label)
                    {
                        LabelSelectFunction ls = gt as LabelSelectFunction;
                        if (ls != null)
                        {
                            ls.Activate();
                            continue;
                        }
                    }
                    if (_geoToolMode == ToolModes.Zoom)
                    {
                        ClickZoomFunction cls = gt as ClickZoomFunction;
                        if (cls != null)
                        {
                            cls.Activate();
                            continue;
                        }
                    }
                }
            }
        }

        /// <summary>
        /// Gets or sets the back buffer.  The back buffer should be in Format32bbpArgb bitmap.
        /// If it is not, then the image on the back buffer will be copied from the supplied image.
        /// </summary>
        [Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility.Hidden)]
        public Image BufferedImage
        {
            get { return _geoMapFrame.BufferImage; }
            set { _geoMapFrame.BufferImage = value; }
        }

        /// <summary>
        /// If this is true, then point layers in the map will only draw points that are 
        /// more than 50% revealed.  This should increase drawing speed for layers that have
        /// a large number of points.
        /// </summary>
        public bool CollisionDetection
        {
            get { return _collisionDetection; }
            set { _collisionDetection = true; }
        }


        /// <summary>
        /// Gets the geographic bounds of all of the different data layers currently visible on the map.
        /// </summary>
        [Category("Bounds"),
         Description("Gets the geographic bounds of all of the different data layers currently visible on the map."),
        Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility.Hidden)]
        public IEnvelope Envelope
        {
            get { return _geoMapFrame.Envelope; }
        }

        /// <summary>
        /// Gets or sets the geographic extents to show in the view.
        /// </summary>
        [Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility.Hidden)]
        public IEnvelope Extents
        {
            get { return _geoMapFrame.ViewExtents; }
            set
            {
                IEnvelope ext = value.Copy();
                if (_geoMapFrame.ExtendBuffer)
                {
                    ext.ExpandBy(ext.Width, ext.Height);
                }
                _geoMapFrame.Extents = ext;


                Invalidate();
            }
        }

        /// <summary>
        /// Gets or sets a boolean that indicates whether or not
        /// the drawing layers should cache off-screen data to
        /// the buffer.  Panning will be much more elegant,
        /// but zooming, selecting and resizing will take a 
        /// performance penalty.
        /// </summary>
        [Category("Behavior"), Description("Gets or sets a boolean that indicates whether or not zooming will also retrieve content immediately around the map so that panning pulls new content onto the screen.")]
        public bool ExtendBuffer
        {
            get { return MapFrame.ExtendBuffer; }
            set { MapFrame.ExtendBuffer = value; }
        }

        /// <summary>
        /// Gets or sets the MapFrame that should be displayed in this map.
        /// </summary>
        [Serialize("MapFrame"), Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility.Hidden)]
        public IMapFrame MapFrame
        {
            get { return _geoMapFrame; }
            set
            {
                OnExcludeMapFrame(_geoMapFrame);
                _geoMapFrame = value;
                OnIncludeMapFrame(_geoMapFrame);
                MapFrame.ResetBuffer();
                Invalidate();
            }
        }
        /// <summary>
        /// Handles removing event handlers for the map frame
        /// </summary>
        /// <param name="mapFrame"></param>
        protected virtual void OnExcludeMapFrame(IMapFrame mapFrame)
        {
            if (mapFrame == null) return;
            mapFrame.UpdateMap -= GeoMapFrameUpdateMap;
            mapFrame.ScreenUpdated -= GeoMapFrameScreenUpdated;
            mapFrame.ItemChanged -= GeoMapFrameItemChanged;
            mapFrame.BufferChanged -= _geoMapFrame_BufferChanged;
            mapFrame.SelectionChanging -= _geoMapFrame_SelectionChanging;
            mapFrame.SelectionChanged -= _geoMapFrame_SelectionChanged;
            if(Legend != null)
            {
                Legend.RemoveMapFrame(mapFrame, true);
            }
        }

        /// <summary>
        /// Handles adding new event handlers to the map frame
        /// </summary>
        /// <param name="mapFrame"></param>
        protected virtual void OnIncludeMapFrame(IMapFrame mapFrame)
        {
            if (mapFrame == null)
            {
                if (Legend == null) return;
                Legend.RefreshNodes();
                return;
            }
            mapFrame.Parent = this;
            mapFrame.UpdateMap += GeoMapFrameUpdateMap;
            mapFrame.ScreenUpdated += GeoMapFrameScreenUpdated;
            mapFrame.ItemChanged += GeoMapFrameItemChanged;
            mapFrame.BufferChanged += _geoMapFrame_BufferChanged;
            mapFrame.SelectionChanging += _geoMapFrame_SelectionChanging;
            mapFrame.SelectionChanged += _geoMapFrame_SelectionChanged;
            if (Legend == null) return;
            Legend.AddMapFrame(mapFrame);
        
        }

        void _geoMapFrame_SelectionChanged(object sender, EventArgs e)
        {
            OnSelectionChanged();
        }

        private void _geoMapFrame_SelectionChanging(object sender, FeatureLayerSelectionEventArgs e)
        {
            OnSelectionChanging(sender, e);
        }

        /// <summary>
        /// Occurs when the selection is changed
        /// </summary>
        /// <param name="sender"></param>
        /// <param name="e"></param>
        protected virtual void OnSelectionChanging(object sender, FeatureLayerSelectionEventArgs e)
        {
            if (SelectionChanging != null) SelectionChanging(sender, e);
        }

        /// <summary>
        /// Occurs after the selection is updated on all the layers
        /// </summary>
        protected virtual void OnSelectionChanged()
        {
            if (SelectionChanged != null) SelectionChanged(this, new EventArgs());
        }

        private void _geoMapFrame_BufferChanged(object sender, ClipArgs e)
        {
            Rectangle view = MapFrame.View;
            foreach (Rectangle clip in e.ClipRectangles)
            {
                if (clip.IsEmpty == false)
                {
                    Rectangle mapClip = new Rectangle(clip.X - view.X, clip.Y - view.Y, clip.Width, clip.Height);
                    Invalidate(mapClip);
                }
            }
        }

      


        /// <summary>
        /// Gets or sets the collection of layers
        /// </summary>
        [Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility.Hidden)]
        public IMapLayerCollection Layers
        {
            get
            {
                if (_geoMapFrame != null) return _geoMapFrame.Layers;
                return null;
            }
        }

        /// <summary>
        /// Gets or sets the legend to use when showing the layers from this map
        /// </summary>
        public ILegend Legend
        {
            get { return _legend; }
            set
            {
                _legend = value;
                if (_legend != null)
                {
                    _legend.AddMapFrame(_geoMapFrame);
                }
            }
        }


        IFrame IBasicMap.MapFrame
        {
            get { return _geoMapFrame; }
        }

        /// <summary>
        /// Gets or sets the progress handler for this component.
        /// </summary>
        public IProgressHandler ProgressHandler
        {
            get { return _progressHandler; }
            set { _progressHandler = value; }
        }

        #endregion

        #region Protected Methods

        /// <summary>
        /// Occurs when this control tries to paint the background.
        /// </summary>
        /// <param name="e"></param>
        protected override void OnPaintBackground(PaintEventArgs e)
        {
            //base.OnPaintBackground(e);
        }

        /// <summary>
        /// Perform custom drawing
        /// </summary>
        /// <param name="e"></param>
        protected override void OnPaint(PaintEventArgs e)
        {
            if (_geoMapFrame.IsPanning) return;

            Rectangle clip = e.ClipRectangle;
            if (clip.IsEmpty) clip = ClientRectangle;
            Bitmap stencil = new Bitmap(clip.Width, clip.Height, PixelFormat.Format32bppArgb);
            Graphics g = Graphics.FromImage(stencil);
            Brush b = new SolidBrush(BackColor);
            g.FillRectangle(b, new Rectangle(0, 0, stencil.Width, stencil.Height));
            b.Dispose();
            Matrix m = new Matrix();
            m.Translate(-clip.X, -clip.Y);
            g.Transform = m;


            _geoMapFrame.Draw(new PaintEventArgs(g, e.ClipRectangle));

            MapDrawArgs args = new MapDrawArgs(g, clip, _geoMapFrame);
            foreach (IMapFunction tool in _basicFunctions.Values)
            {
                if (tool.Enabled) tool.Draw(args);
            }
            g.Dispose();

            e.Graphics.DrawImageUnscaled(stencil, clip.X, clip.Y);
            stencil.Dispose();
            if (_collectAfterDraw) GC.Collect();
        }

        /// <summary>
        /// Captures an image of whatever the contents of the back buffer would be at the size of the screen.
        /// </summary>
        /// <returns></returns>
        public Bitmap SnapShot()
        {
            Rectangle clip = ClientRectangle;
            Bitmap stencil = new Bitmap(clip.Width, clip.Height, PixelFormat.Format32bppArgb);
            Graphics g = Graphics.FromImage(stencil);
            g.FillRectangle(Brushes.White, new Rectangle(0, 0, stencil.Width, stencil.Height));

            // Translate the buffer so that drawing occurs in client coordinates, regardless of whether
            // there is a clip rectangle or not.
            Matrix m = new Matrix();
            m.Translate(-clip.X, -clip.Y);
            g.Transform = m;

            _geoMapFrame.Draw(new PaintEventArgs(g, clip));
            g.Dispose();
            return stencil;
        }

        /// <summary>
        /// Creates a snapshot that is scaled to fit to a bitmap of the specified width.
        /// </summary>
        /// <param name="width">The width of the desired bitmap</param>
        /// <returns>A bitmap with the specified width</returns>
        public Bitmap SnapShot(int width)
        {
            int height = (int) (width*(MapFrame.Extents.Height/MapFrame.Extents.Width));
            Bitmap bmp = new Bitmap(height, width);
            Graphics g = Graphics.FromImage(bmp);
            g.Clear(Color.White);
            _geoMapFrame.Print(g, new Rectangle(0, 0, width, height));
            g.Dispose();
            return bmp;
        }


        /// <summary>
        /// Fires the DoMouseDoubleClick method on the ActiveTools
        /// </summary>
        /// <param name="e"></param>
        protected override void OnMouseDoubleClick(MouseEventArgs e)
        {
            GeoMouseArgs args = new GeoMouseArgs(e, this);
            foreach (IMapFunction tool in _basicFunctions.Values)
            {
                if (tool.Enabled)
                {
                    tool.DoMouseDoubleClick(args);
                    if (args.Handled) break;
                }
                
            }

            base.OnMouseDoubleClick(e);
        }

        /// <summary>
        /// Fires the OnMouseDown event on the Active Tools
        /// </summary>
        /// <param name="e"></param>
        protected override void OnMouseDown(MouseEventArgs e)
        {
            GeoMouseArgs args = new GeoMouseArgs(e, this);
            foreach (IMapFunction tool in _basicFunctions.Values)
            {
                if (tool.Enabled)
                {
                    tool.DoMouseDown(args);
                    if (args.Handled) break;
                }
            }

            base.OnMouseDown(e);
        }

        /// <summary>
        /// Fires the OnMouseUp event on the Active Tools
        /// </summary>
        /// <param name="e"></param>
        protected override void OnMouseUp(MouseEventArgs e)
        {
            GeoMouseArgs args = new GeoMouseArgs(e, this);
            if (_resizing && e.Button == MouseButtons.Left)
            {
                _resizing = false;
                OnResized();
            }
            foreach (IMapFunction tool in _basicFunctions.Values)
            {
                if (tool.Enabled)
                {
                    tool.DoMouseUp(args);
                    if (args.Handled) break;
                }
            }
            base.OnMouseUp(e);
        }

        /// <summary>
        /// Fires the OnResized event on the Active Tools
        /// </summary>
        protected virtual void OnResized()
        {
            _geoMapFrame.ResetBuffer();
            if (Resized == null) return;
            Resized(this, new EventArgs());
        }

        /// <summary>
        /// Fires the OnMouseMove event on the Active Tools
        /// </summary>
        /// <param name="e"></param>
        protected override void OnMouseMove(MouseEventArgs e)
        {
            GeoMouseArgs args = new GeoMouseArgs(e, this);
            foreach (IMapFunction tool in _basicFunctions.Values)
            {
                
                if (tool.Enabled)
                {
                    tool.DoMouseMove(args);
                    if (args.Handled) break;
                }
            }
            if (GeoMouseMove != null)
            {
                GeoMouseMove(this, new GeoMouseArgs(e, this));
            }
            base.OnMouseMove(e);
        }

        /// <summary>
        /// Fires the OnMouseWheel event for the active tools
        /// </summary>
        /// <param name="e"></param>
        protected override void OnMouseWheel(MouseEventArgs e)
        {
            GeoMouseArgs args = new GeoMouseArgs(e, this);
            foreach (IMapFunction tool in _basicFunctions.Values)
            {
                if (tool.Enabled)
                {
                    tool.DoMouseWheel(args);
                    if (args.Handled) break;
                }
            }
            base.OnMouseWheel(e);
        }


        /// <summary>
        /// Instructs the map to update the specified clipRectangle by drawing it to the back buffer.
        /// </summary>
        /// <param name="clipRectangle"></param>
        public void RefreshMap(Rectangle clipRectangle)
        {
            IEnvelope region = _geoMapFrame.BufferToProj(clipRectangle);
            _geoMapFrame.Invalidate(region);
        }

        /// <summary>
        ///
        /// </summary>
        /// <param name="e"></param>
        protected virtual void OnFinishedRefresh(EventArgs e)
        {
            if (FinishedRefresh != null)
            {
                FinishedRefresh(this, e);
            }
        }


        /// <summary>
        /// Converts a single point location into an equivalent geographic coordinate
        /// </summary>
        /// <param name="position">The client coordiante relative to the map control</param>
        /// <returns>The geogrpahic ICoordinate interface</returns>
        public Coordinate PixelToProj(Point position)
        {
            if (ExtendBuffer)
            {
                Point loc = position;
                loc.X += Width;
                loc.Y += Height;
                return _geoMapFrame.PixelToProj(loc);
            }
            return _geoMapFrame.PixelToProj(position);
        }

        /// <summary>
        /// Converts a rectangle in pixel coordinates relative to the map control into
        /// a geographic envelope.
        /// </summary>
        /// <param name="rect">The rectangle to convert</param>
        /// <returns>An IEnvelope interface</returns>
        public IEnvelope PixelToProj(Rectangle rect)
        {
            if (ExtendBuffer)
            {
                Rectangle r2 = rect;
                r2.X += Width;
                r2.Y += Height;
                return _geoMapFrame.PixelToProj(r2);
            }
            return _geoMapFrame.PixelToProj(rect);
        }

        /// <summary>
        /// Converts a single geographic location into the equivalent point on the 
        /// screen relative to the top left corner of the map.
        /// </summary>
        /// <param name="location">The geographic position to transform</param>
        /// <returns>A System.Drawing.Point with the new location.</returns>
        public Point ProjToPixel(Coordinate location)
        {
            if (ExtendBuffer)
            {

                Point loc = _geoMapFrame.ProjToPixel(location);
                loc.X -= Width;
                loc.Y -= Height;
                return loc;
            }
            return _geoMapFrame.ProjToPixel(location);
        }

        /// <summary>
        /// Converts a single geographic envelope into an equivalent Rectangle
        /// as it would be drawn on the screen.
        /// </summary>
        /// <param name="env">The geographic IEnvelope</param>
        /// <returns>A System.Drawing.Rectangle</returns>
        public Rectangle ProjToPixel(IEnvelope env)
        {
            if (ExtendBuffer)
            {

                Rectangle rect = _geoMapFrame.ProjToPixel(env);
                rect.X -= Width;
                rect.Y -= Height;
                return rect;
            }
            return _geoMapFrame.ProjToPixel(env);
        }

        /// <summary>
        /// Zooms in one notch, so that the scale becomes larger and the features become larger.
        /// </summary>
        public void ZoomIn()
        {
            MapFrame.ZoomIn();
        }

        /// <summary>
        /// Zooms out one notch so that the scale becomes smaller and the features become smaller.
        /// </summary>
        public void ZoomOut()
        {
            MapFrame.ZoomOut();
        }


        /// <summary>
        /// 
        /// </summary>
        /// <param name="e"></param>
        protected override void OnResize(EventArgs e)
        {
            if (_geoMapFrame == null) return;
            _geoMapFrame.Invalidate();
            Invalidate(); // invalidate using the existing back buffer
            _resizing = true;
            base.OnResize(e);
        }

        #endregion
    }
}