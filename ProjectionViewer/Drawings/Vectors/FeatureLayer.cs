//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The core libraries for the MapWindow 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is MapWindow.dll for the MapWindow 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Drawing;
using System.Windows.Forms;
using MapWindow.Data;
using MapWindow.Forms;
using MapWindow.Geometries;
using MapWindow.Main;
using System.Linq;
using MapWindow.Serialization;
namespace MapWindow.Drawing
{
    /// <summary>
    /// This is should not be instantiated because it cannot in itself perform the necessary functions.
    /// Instead, most of the specified functionality must be implemented in the more specific classes.
    /// This is also why there is no direct constructor for this class.  You can use the static
    /// "FromFile" or "FromFeatureLayer" to create FeatureLayers from a file.
    /// </summary>
    public abstract class FeatureLayer : Layer, IFeatureLayer
    {
       

        #region Events

        /// <summary>
        /// Occurs before the attribute table is displayed, also allowing this event to be handled.
        /// </summary>
        public event HandledEventHandler ViewAttributes;

        /// <summary>
        /// Occurs before the label setup dialog is displayed, allowing the event to be handled.
        /// </summary>
        public event HandledEventHandler LabelSetup;

        /// <summary>
        /// Occurs after a snapshot is taken, and contains an event argument with the bitmap
        /// to be displayed.
        /// </summary>
        public event EventHandler<SnapShotEventArgs> SnapShotTaken;

        /// <summary>
        /// Occurs after a new symbolic scheme has been applied to the layer.
        /// </summary>
        public event EventHandler SchemeApplied;



        #endregion

        #region Variables


       
        private LabelSetup _labelDialog;

        private ILabelLayer _labelLayer;
        private string _name;
        private IFeatureScheme _scheme;
        private ISelection _selectedFeatures;
        private ISelection _unselectedFeatures;
        private IDrawingFilter _drawingFilter;
        private bool _showLabels;
        private Rectangle _drawingBounds;
        private IFeatureSymbolizer _featureSymbolizer;
        private IFeatureSymbolizer _selectionFeatureSymbolizer;
        private IDictionary<IFeatureCategory, IEnvelope> _categoryExtents;
        
        #endregion

        #region Constructors


        /// <summary>
        /// Constructor
        /// </summary>
        /// <param name="featureSet">The data bearing layer to apply new drawing characteristics to</param>
        protected FeatureLayer(IFeatureSet featureSet)
        {
            Configure(featureSet);
        }
        /// <summary>
        /// Constructor
        /// </summary>
        /// <param name="featureSet">The data bearing layer to apply new drawing characteristics to</param>
        /// <param name="container">The container this layer should be added to</param>
        protected FeatureLayer(IFeatureSet featureSet, ICollection<ILayer> container):base(container)
        {
            Configure(featureSet);
        }
        /// <summary>
        /// Constructor
        /// </summary>
        /// <param name="featureSet">The data bearing layer to apply new drawing characteristics to</param>
        /// <param name="container">The container this layer should be added to</param>
        /// <param name="progressHandler">A progress handler for receiving status messages</param>
        protected FeatureLayer(IFeatureSet featureSet, ICollection<ILayer> container, IProgressHandler progressHandler)
            : base(container, progressHandler)
        {
            Configure(featureSet);
        }


        private void Configure(IFeatureSet featureSet)
        {
            _categoryExtents = new Dictionary<IFeatureCategory, IEnvelope>();
            _drawingBounds = new Rectangle(-32000, -32000, 64000, 64000);
            DataSet = featureSet;
            LegendText = featureSet.Name;
            _name = featureSet.Name;
            ContextMenuItems.Insert(2, new MenuItem("View Attributes", ViewAttributesClick));
            ContextMenuItems.Insert(3, new MenuItem("Set Dynamic Visibility", SetDynamicVisibility));
            MenuItem label = new MenuItem("Labeling");
            label.MenuItems.Add(new MenuItem("Label Setup", LabelSetupClick));
            label.MenuItems.Add(new MenuItem("Set Dynamic Visibility", LabelExtentsClick));
            ContextMenuItems.Insert(4, label);
            MenuItem selection = new MenuItem("Selection");
            ContextMenuItems.Insert(5, selection);
            selection.MenuItems.Add(new MenuItem("Zoom to Selected Features", SelectionZoomClick));
            selection.MenuItems.Add(new MenuItem("Create Layer from Selected Features", SelectionToLayerClick));

            
            // Categories and selections
           
            _drawingFilter = new DrawingFilter(DataSet.Features, _scheme, 5000);

            // these are like a stored procedure that only care about the selection and no other drawing characteristics.
            _selectedFeatures = new Selection(_drawingFilter);
            _selectedFeatures.Changed += SelectedFeaturesChanged;
            _unselectedFeatures = new Selection(_drawingFilter);
            _labelDialog = new LabelSetup();
            _labelDialog.ChangesApplied += LabelDialogChangesApplied;

          
           
        }

        void DataSetVerticesInvalidated(object sender, EventArgs e)
        {
            Invalidate();
        }

        /// <summary>
        /// Indicates that this layer should be selected
        /// </summary>
        /// <param name="sender"></param>
        /// <param name="e"></param>
        protected void SelectLayerClick(object sender, EventArgs e)
        {
            OnLayerSelected();
        }

        void SetDynamicVisibility(object sender, EventArgs e)
        {
            UseDynamicVisibility = true;
            DynamicVisibilityWidth = MapFrame.Extents.Width;
        }

        void LabelExtentsClick(object sender, EventArgs e)
        {
            if (_labelLayer != null)
            {
                _labelLayer.UseDynamicVisibility = true;
                _labelLayer.DynamicVisibilityWidth = MapFrame.Extents.Width;
            }
        }

        void SelectionZoomClick(object sender, EventArgs e)
        {
            if (SelectedFeatures.Count == 0) return;
            OnZoomToLayer(SelectedFeatures.Envelope);
        }

        void SelectionToLayerClick(object sender, EventArgs e)
        {
            IFeatureLayer newLayer;
            if (CreateLayerFromSelectedFeatures(out newLayer))
            {
                IGroup grp = GetParentItem() as IGroup;
                if (grp != null)
                {
                    int index = grp.Layers.IndexOf(this);
                    grp.Layers.Insert(index + 1, newLayer);
                }
                newLayer.LegendText = LegendText + " selection";
            }
        }

        void SelectedFeaturesChanged(object sender, EventArgs e)
        {
            OnSelectionChanging(_selectedFeatures);
            OnItemChanged();
            OnSelectionChanged();
        }

        void LabelDialogChangesApplied(object sender, EventArgs e)
        {
            _labelLayer.CopyProperties(_labelDialog.Layer);
            _labelLayer.CreateLabels();
            if(MapFrame != null)MapFrame.Invalidate();           
        }


        #endregion


        #region Methods

        /// <summary>
        /// Applies the specified scheme to this layer, applying the filter constraints in the scheme.
        /// It is at this time when features are grouped as a one-time operation into their symbol
        /// categories, so that this doesn't have to happen independantly each drawing cycle.
        /// </summary>
        /// <param name="inScheme">The scheme to be applied to this layer.</param>
        public void ApplyScheme(IFeatureScheme inScheme)
        {
            OnApplyScheme(inScheme);
        }

        /// <summary>
        /// Clears the current selection, reverting the geometries back to their
        /// normal colors.
        /// </summary>
        /// <param name="affectedArea">An out value that represents the envelope that was modified by the clear selection instruction</param>
        public override bool ClearSelection(out IEnvelope affectedArea)
        {
            affectedArea = _selectedFeatures.Envelope;
            bool changed = false;
            if(IsWithinLegendSelection() || _scheme.IsWithinLegendSelection())
            {
                if (_selectedFeatures.Count > 0) changed = true;
                _selectedFeatures.Clear();
            }
            else
            {
                SuspendChangeEvent();
                IDictionary<IFeature, IDrawnState> drawnStates = DrawingFilter.DrawnStates;
                foreach (IFeatureCategory category in _scheme.GetCategories())
                {
                    if(category.IsWithinLegendSelection())
                    {
                        IFeatureCategory cat = category;
                        var query = from KeyValuePair<IFeature, IDrawnState> pair in drawnStates
                                    where pair.Value.SchemeCategory == cat && pair.Value.IsSelected
                                    select pair.Key;
                        List<IFeature> selectedList = query.ToList();
                        // Don't pass query directly in here, or it will be trying to modify the original list.
                        if (selectedList.Count > 0) changed = true;
                        _selectedFeatures.RemoveRange(selectedList);
                    }
                }
                ResumeChangeEvent();
            }
            return changed;
        }


        /// <summary>
        /// This method actaully draws the image to the snapshot using the graphics object.  This should be overridden in 
        /// sub-classes because the drawing methods are very different.
        /// </summary>
        /// <param name="g">A graphics object to draw to</param>
        /// <param name="p">A projection handling interface designed to translate geographic coordinates to screen coordinates</param>
        public virtual void DrawSnapShot(Graphics g, IProj p)
        {

            throw new NotImplementedException("This should be overridden in sub-classes");
        }


        /// <summary>
        /// Saves a featureset with only the selected features to the specified filename.
        /// </summary>
        /// <param name="filename">The string filename to export features to.</param>
        public void ExportSelection(string filename)
        {
            FeatureSet fs = _selectedFeatures.ToFeatureSet();
            fs.SaveAs(filename, true);
        }

        /// <summary>
        /// This is testing the idea of using an input parameter type that is marked as out
        /// instead of a return type.
        /// </summary>
        /// <param name="result">The result of the creation</param>
        /// <returns>Boolean, true if a layer can be created</returns>
        public virtual bool CreateLayerFromSelectedFeatures(out IFeatureLayer result)
        {
            // This needs to be overridden at the higher levels where drawing function
            // and point types exist, but is available here so that you don't need
            // to know what kind of feature layer you have to create an output layer.
            result = null;
            return false;
        }

        /// <summary>
        /// This method inverts the selection for the specified region.  Members already a part of the selection
        /// will be removed from the selection, while members that are not a part of the selection will be added
        /// to the selection.
        /// </summary>
        /// <param name="tolerant">The region specifying where featuers should be added or removed from the selection</param>
        /// <param name="strict">With polygon selection it is better not to allow any tolerance since the polygons already contain it</param>
        /// <param name="affectedArea">The geographic region that will be impacted by the changes</param>
        /// <param name="selectionMode">The SelectionModes enumeration that clarifies how the features should interact with the region</param>
        public override bool InvertSelection(IEnvelope tolerant, IEnvelope strict, SelectionModes selectionMode, out IEnvelope affectedArea)
        {
            affectedArea = _selectedFeatures.Envelope;
            IEnvelope region = tolerant;
            if(DataSet.FeatureType == FeatureTypes.Polygon)
            {
                region = strict;
            }
            List<IFeature> regionFeatures = DataSet.Select(region);
            bool changed = false;
            if (IsWithinLegendSelection() || _scheme.IsWithinLegendSelection())
            {
                _selectedFeatures.SelectionMode = selectionMode;
                changed = _selectedFeatures.InvertSelection(region, out affectedArea);
            }
            else
            {
                SuspendChangeEvent();
                IDictionary<IFeature, IDrawnState> drawnStates = DrawingFilter.DrawnStates;
                foreach (IFeatureCategory category in _scheme.GetCategories())
                {
                    if (!category.IsWithinLegendSelection()) continue;
                    IFeatureCategory cat = category;
                    var query = from KeyValuePair<IFeature, IDrawnState> pair in drawnStates
                                where pair.Value.SchemeCategory == cat
                                select pair.Key;
                    List<IFeature> selectedList = query.ToList();

                    // The feature should be in both lists.
                    IEnumerable<IFeature> selectedRegionList = selectedList.Intersect(regionFeatures);

                    if (selectedRegionList.Count() > 0) changed = true;
                    foreach (IFeature feature in selectedRegionList)
                    {
                        drawnStates[feature].IsSelected = !drawnStates[feature].IsSelected;
                        affectedArea.ExpandToInclude(feature.Envelope);
                    }
                }
                ResumeChangeEvent();
            }
            return changed;

        }

        /// <summary>
        /// Cycles through all the features and selects them
        /// </summary>
        public virtual void SelectAll()
        {
            if (IsWithinLegendSelection() || _scheme.IsWithinLegendSelection())
            {
                _selectedFeatures.AddRange(DataSet.Features);
            }
            else
            {
                SuspendChangeEvent();
                IDictionary<IFeature, IDrawnState> drawnStates = DrawingFilter.DrawnStates;
                foreach (IFeatureCategory category in _scheme.GetCategories())
                {
                    if (!category.IsWithinLegendSelection()) continue;
                    IFeatureCategory cat = category;
                    var query = from KeyValuePair<IFeature, IDrawnState> pair in drawnStates
                                where pair.Value.SchemeCategory == cat && pair.Value.IsSelected == false
                                select pair.Key;
                    List<IFeature> selectedList = query.ToList();
                    _selectedFeatures.AddRange(selectedList);
                }
                ResumeChangeEvent();
            }
        }
       
        /// <summary>
        /// Highlights the values in the specified region, and returns the affected area from the selection,
        /// which should allow for slightly faster drawing in cases where only a small area is changed.
        /// This will also specify the method by which members should be selected.
        /// </summary>
        /// <param name="tolerant">The envelope to change</param>
        /// <param name="affectedArea">The geographic envelope of the region impacted by the selection.</param>
        /// <param name="selectionMode">The selection mode that clarifies the rules to use for selection.</param>
        /// <returns>Boolean, true if items were selected.</returns>
        public override bool Select(IEnvelope tolerant, IEnvelope strict, SelectionModes selectionMode, out IEnvelope affectedArea)
        {
            IEnvelope region = tolerant;
            if(DataSet.FeatureType == FeatureTypes.Polygon) region = strict;
            affectedArea = _selectedFeatures.Envelope;
            List<IFeature> regionFeatures = DataSet.Select(region);
            bool changed = false;
            if (IsWithinLegendSelection() || _scheme.IsWithinLegendSelection())
            {
                _selectedFeatures.SelectionMode = selectionMode;
                changed = _selectedFeatures.AddRegion(region, out affectedArea);
            }
            else
            {
                SuspendChangeEvent();
                IDictionary<IFeature, IDrawnState> drawnStates = DrawingFilter.DrawnStates;
                foreach (IFeatureCategory category in _scheme.GetCategories())
                {
                    if (!category.IsWithinLegendSelection()) continue;
                    IFeatureCategory cat = category;
                    var query = from KeyValuePair<IFeature, IDrawnState> pair in drawnStates
                                where pair.Value.SchemeCategory == cat && pair.Value.IsSelected == false
                                select pair.Key;
                    List<IFeature> selectedList = query.ToList();

                    // The feature should be in both lists.
                    IEnumerable<IFeature> selectedRegionList = selectedList.Intersect(regionFeatures);

                    if (selectedRegionList.Count() > 0) changed = true;
                    _selectedFeatures.AddRange(selectedRegionList);
                    foreach (IFeature feature in selectedRegionList)
                    {
                        affectedArea.ExpandToInclude(feature.Envelope);
                    }
                }
                ResumeChangeEvent();
            }
            return changed;
            
        }

       

        /// <summary>
        /// Selects the specified list of features.  If the specified feature is already selected,
        /// this method will not alter it.  This will only fire a single SelectionExtended event,
        /// rather than firing it for each member selected.
        /// </summary>
        /// <param name="featureIndices">A List of integers representing the zero-based feature index values</param>
        /// <returns>boolean if any changes occur</returns>
        public void Select(IEnumerable<int> featureIndices)
        {
            foreach (int fid in featureIndices)
            {
                _selectedFeatures.Add(DataSet.Features[fid]);
            }
           
        }


        /// <summary>
        /// Selects a single feature specified by the integer index in the Features list.
        /// </summary>
        /// <param name="featureIndex">The zero-based integer index of the feature.</param>
        /// <returns>Boolean that is true if the specified feature was successfully selected</returns>
        public void Select(int featureIndex)
        {
            _selectedFeatures.Add(DataSet.Features[featureIndex]);
        }

        /// <summary>
        /// Selects the specified feature
        /// </summary>
        /// <param name="feature">The feature to select</param>
        public void Select(IFeature feature)
        {
            _selectedFeatures.Add(feature);

        }

        /// <summary>
        /// Selects all the features in this layer that are associated
        /// with the specified attribute.  This automatically relaces the existing selection.
        /// </summary>
        /// <param name="filterExpression">The string expression to
        /// identify based on attributes the features to select.</param>
        public void SelectByAttribute(string filterExpression)
        {
            SelectByAttribute(filterExpression, ModifySelectionModes.Replace);
        }

        /// <summary>
        /// Modifies the features with a new selection based on the modifyMode.
        /// </summary>
        /// <param name="filterExpression">The string filter expression to use</param>
        /// <param name="modifyMode">Determines how the newly chosen features should interact with the existing selection</param>
        public void SelectByAttribute(string filterExpression, ModifySelectionModes modifyMode)
        {
            List<IFeature> newSelection = DataSet.SelectByAttribute(filterExpression);
            if (modifyMode == ModifySelectionModes.Replace)
            {
                _selectedFeatures.SuspendChanges();
                _selectedFeatures.Clear();
                _selectedFeatures.AddRange(newSelection);
                _selectedFeatures.ResumeChanges();
            }
            if (modifyMode == ModifySelectionModes.Append)
            {
                _selectedFeatures.SuspendChanges();
                _selectedFeatures.AddRange(newSelection);
                _selectedFeatures.ResumeChanges();
            }
            if (modifyMode == ModifySelectionModes.SelectFrom)
            {
               
                List<IFeature> condition1 = _selectedFeatures.ToList();
                IEnumerable<IFeature> result = condition1.Intersect(newSelection);
                _selectedFeatures.SuspendChanges();
                _selectedFeatures.Clear();
                _selectedFeatures.AddRange(result);
                _selectedFeatures.ResumeChanges();
            }
            if (modifyMode == ModifySelectionModes.Subtract)
            {
                _selectedFeatures.SuspendChanges();
                _selectedFeatures.RemoveRange(newSelection);
                _selectedFeatures.ResumeChanges();
            }
        }
        

        /// <summary>
        /// Creates a bitmap of the requested size that covers the specified geographic extent using
        /// the current symbolizer for this layer.  This does not have any drawing optimizations,
        /// or techniques to speed up performance and should only be used in special cases like
        /// draping of vector content onto a texture.  It also doesn't worry about selections.
        /// </summary>
        /// <param name="geographicExtent">The extent to use when computing the snapshot.</param>
        /// <param name="width">The integer height of the bitmap.  The height is calculated based on 
        /// the aspect ratio of the specified geographic extent.</param>
        /// <returns>A Bitmap object</returns>
        public Bitmap SnapShot(IEnvelope geographicExtent, int width)
        {
            int height = Convert.ToInt32((geographicExtent.Height / geographicExtent.Width) * width);
            Bitmap bmp = new Bitmap(width, height, System.Drawing.Imaging.PixelFormat.Format32bppArgb);
            Graphics g = Graphics.FromImage(bmp);
            ImageProjection p = new ImageProjection(geographicExtent, new Rectangle(0, 0, width, height));
            DrawSnapShot(g, p);
            g.Dispose();
            OnSnapShotTaken(bmp);
            return bmp;

        }

        

        /// <summary>
        /// Displays a form with the attributes for this shapefile.
        /// </summary>
        public void ShowAttributes()
        {
            // Allow derived classes to prevent this
            HandledEventArgs result = new HandledEventArgs(false);
            OnViewAttributes(result);
            if (result.Handled) return;

            AttributeDialog frm = new AttributeDialog(this);
            if (DataSet.DataTable == null)
            {
                DataSet.FillAttributes(); // load attributes the first time they are needed, not at the first load
            }
            frm.DisplayFilePathLable(DataSet.Filename);
            frm.FeatureSetData = DataSet;
            frm.DataSource = DataSet.DataTable;
            frm.Show();
            frm.SelectionChanged += FrmSelectionChanged;
            frm.SelectioinZoom += FrmSelectioinZoom;
            frm.RefreshMap += FrmRefreshMap;
            frm.ZoomToShapeBeingEdited += frm_ZoomToShapeBeingEdited;
        }

        void frm_ZoomToShapeBeingEdited(object sender, EventArgs e)
        {
            //this will zoom to Edited features
            AttributeDialog frm = sender as AttributeDialog;
            int index = frm.CurrentIndexRow;
            this.ParentMapFrame().Extents = DataSet.Features[index].Envelope;
            OnItemChanged();
        }


        void FrmRefreshMap(object sender, EventArgs e)
        {
            this.ClearSelection();
            OnItemChanged();
        }


        void FrmSelectioinZoom(object sender, EventArgs e)
        {
            //this will zoom to selected features
            this.ParentMapFrame().Extents = SelectedFeatures.Envelope;
            OnItemChanged();
        }


        void FrmSelectionChanged(object sender, EventArgs e)
        {
            AttributeDialog frm = sender as AttributeDialog;
            List<IFeature> features = new List<IFeature>();
            if (frm != null)
            {
                foreach (DataGridViewRow row in frm.Selection)
                {
                    features.Add(DataSet.Features[row.Index]);
                }
                frm.DisplaySelectedRowNumberLable(frm.Selection.Count);
            }
            
            SelectedFeatures.Clear();
            SelectedFeatures.AddRange(features);
            OnItemChanged();
        }

        /// <summary>
        /// Unselects all the features that are currently selected
        /// </summary>
        public virtual void UnSelectAll()
        {
            SelectedFeatures.Clear();
        }

        /// <summary>
        /// Unselects the specified features.  If any features already unselected, they are ignored.
        /// This will only fire a single Selection
        /// </summary>
        /// <param name="featureIndices"></param>
        /// <returns>Boolean that is true if the selection was changed.</returns>
        public void UnSelect(IEnumerable<int> featureIndices)
        {
            foreach (int fid in featureIndices)
            {
                _selectedFeatures.Remove(DataSet.Features[fid]);
            }
      
        }

        /// <summary>
        /// Unselects the specified feature.
        /// </summary>
        /// <param name="featureIndex">The integer representing the feature to unselect.</param>
        /// <returns>Boolean, true if the feature was unselected.</returns>
        public void UnSelect(int featureIndex)
        {
            _selectedFeatures.Remove(DataSet.Features[featureIndex]);
        }

        /// <summary>
        /// Removes the specified feature from the selection.
        /// </summary>
        /// <param name="feature">The feature to unselect.</param>
        public void UnSelect(IFeature feature)
        {
            _selectedFeatures.Remove(feature);
        }

        /// <summary>
        /// Un-highlights or returns the features from the specified region.  The specified selectionMode
        /// will be used to determine how to choose features.
        /// </summary>
        /// <param name="tolerant">The geographic region to modify</param>
        /// <param name="affectedArea">The geographic envelope that will be visibly impacted by the change</param>
        /// <param name="selectionMode">The selection mode that controls how to choose members relative to the region </param>
        /// <returns>Boolean, true if members were removed from the selection.</returns>
        public override bool UnSelect(IEnvelope tolerant, IEnvelope strict, SelectionModes selectionMode, out IEnvelope affectedArea)
        {
            _selectedFeatures.SelectionMode = selectionMode;
            IEnvelope region = tolerant;
            if(DataSet.FeatureType == FeatureTypes.Polygon) region = strict;
            return _selectedFeatures.RemoveRegion(region, out affectedArea);
        }

        /// <summary>
        /// Occurs when the properties should be shown, and launches a layer dialog.
        /// </summary>
        /// <param name="e"></param>
        protected override void OnShowProperties(HandledEventArgs e)
        {
            FeatureLayerDialog ldg = new FeatureLayerDialog(this);
            ldg.ShowDialog();
            e.Handled = true;
        }
       
        #endregion

        #region Properties

       
        
        /// <summary>
        /// Gets or sets the chunk size on the drawing filter.  This should be controlled
        /// by drawing layers.
        /// </summary>
        protected int ChunkSize
        {
            get { return _drawingFilter.ChunkSize; }
            set { _drawingFilter.ChunkSize = value; }
        }

        /// <summary>
        /// Gets or sets the underlying dataset for this layer, specifically as an IFeatureSet
        /// </summary>
		[Serialize("DataSet", ConstructorArgumentIndex = 0)]
        [Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility.Hidden)]
        public new IFeatureSet DataSet
        {
            get { return base.DataSet as IFeatureSet; }
            set 
            {
                if (DataSet != null) OnIgnoreFeaturesetEvents(DataSet);
                base.DataSet = value;
                OnHandleFeaturesetEvents(DataSet);
            }
        }

        /// <summary>
        /// Gets or sets a rectangle that gives the maximal extent for 2D GDI+ drawing in pixels.
        /// Coordinates outside this range will cause overflow exceptions to occur.
        /// </summary>
        [Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility.Hidden)]
        public Rectangle DrawingBounds
        {
            get { return _drawingBounds; }
            set { _drawingBounds = value; }
        }

        /// <summary>
        /// Gets or sets the drawing filter that can be used to narrow the list of features and then
        /// cycle through those features.  Using a for-each expression on the filter will automatically
        /// apply the constraints specified by the characteristics.
        /// </summary>
        [Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility.Hidden)]
        [ShallowCopy]
        public IDrawingFilter DrawingFilter
        {
            get { return _drawingFilter; }
            set 
            { 
                _drawingFilter = value; 
            }
        }

        /// <summary>
        /// Gets the envelope of the DataSet supporting this FeatureLayer
        /// </summary>
        [Category("General"), Description("Gets the envelope of the DataSet supporting this FeatureLayer")]
        public override IEnvelope Envelope
        {
            get 
            {
                if (DataSet == null) return new Envelope();
                return DataSet.Envelope; 
            }
        }


        /// <summary>
        /// Gets or sets the label layer
        /// </summary>
        [Category("General"), Description("Gets or sets the label layer associated with this feature layer."), ShallowCopy]
        [Serialize("LabelLayer")]
        public virtual ILabelLayer LabelLayer
        {
            get { return _labelLayer; }
            set
            {
                _labelLayer = value;
                _labelLayer.FeatureLayer = this;
                _labelLayer.CreateLabels();
                OnItemChanged();
            }
           
        }

        /// <summary>
        /// Restructures the LegendItems based on whether or not the symbology makes use
        /// of schemes.
        /// </summary>
        [Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility.Hidden)]
        public override IEnumerable<ILegendItem> LegendItems
        {
            get
            {
                if (Symbology.AppearsInLegend)
                {
                    List<ILegendItem> list = new List<ILegendItem>();
                    list.Add(Symbology);
                    return list;
                }
                return Symbology.GetCategories().Cast<ILegendItem>();
            }
        }

        

    
        /// <summary>
        ///  Gets or sets a string name for this layer.  This is not necessarilly the same as the legend text.
        /// </summary>
        [Category("General"), Description("Gets or sets a string name for this layer.  This is not necessarilly the same as the legend text.")]
        public virtual string Name
        {
            get
            {
                return _name;
            }
            set
            {
                _name = value;
            }
        }

       

     

        /// <summary>
        /// Gets the current feature scheme, but to change it ApplyScheme should be called, so that
        /// feature categories are updated as well.
        /// </summary>
        [ShallowCopy]
        public IFeatureScheme Symbology
        {
            get { return _scheme; }
            set 
            {
                if (value == _scheme) return;
                OnExcludeScheme(_scheme);
                _scheme = value;
                OnIncludeScheme(value);
                ApplyScheme(value);
            }
        }

        /// <summary>
        /// Occurs when setting the symbology to a new scheme and allows removing event handlers
        /// </summary>
        /// <param name="scheme"></param>
        protected virtual void OnExcludeScheme(IFeatureScheme scheme)
        {
            if (_scheme == null) return;
            _scheme.ItemChanged -= SchemeItemChanged;
            _scheme.SetParentItem(null);
            _scheme.SelectFeatures -= OnSelectFeatures;
        }

        /// <summary>
        /// Occurs when setting symbology to a new scheme and allows adding event handlers
        /// </summary>
        /// <param name="scheme"></param>
        protected virtual void OnIncludeScheme(IFeatureScheme scheme)
        {
            if (scheme == null) return;
            _scheme.ItemChanged += SchemeItemChanged;
            _scheme.SetParentItem(this);
            _scheme.SelectFeatures += OnSelectFeatures;
        }

        /// <summary>
        /// Occurs when selecting features and fires the SelectByAttribute event with
        /// the expression used as the filter expression
        /// </summary>
        /// <param name="sender"></param>
        /// <param name="e"></param>
        protected virtual void OnSelectFeatures(object sender, ExpressionEventArgs e)
        {
            SelectByAttribute(e.Expression);
        }

     

        /// <summary>
        /// Echoes the ItemChanged event
        /// </summary>
        /// <param name="sender"></param>
        /// <param name="e"></param>
        void SchemeItemChanged(object sender, EventArgs e)
        {
            OnItemChanged(sender);
        }

        /// <summary>
        /// Gets a Selection class that is allows the user to cycle through all the unselected features with
        /// a foreach method, even if the features are in many categories.
        /// </summary>
        [Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility.Hidden)]
        public IFilterCollection SelectedFeatures
        {
            get { return _selectedFeatures; }
        }

       

       
        /// <summary>
        /// Gets or sets whether labels should be drawn.
        /// </summary>
        [Category("Behavior"), Description("Gets or sets whether labels should be drawn."), Serialize("ShowLabels")]
        public virtual bool ShowLabels
        {
            get { return _showLabels; }
            set 
            { 
                _showLabels = value;
                OnItemChanged();
            }
        }

        /// <summary>
        /// Gets or sets and interface for the shared symbol characteristics between point, line and polygon features
        /// </summary>
        [Category("Appearance"), Description("Gets or sets a collection of feature characteristics for this layer."),
        ShallowCopy]
        public virtual IFeatureSymbolizer Symbolizer
        {
            get 
            {
                if (_scheme != null)
                {
                    IEnumerable<IFeatureCategory> categories = _scheme.GetCategories();
                    if (categories != null)
                    {
                        if (categories.Count() > 0)
                        {
                            return categories.First().Symbolizer;
                        }
                    }
                }
                return _featureSymbolizer;

            }
            set
            {
                value.SetParentItem(this);
                bool defaultExisted = false;
                if (_scheme != null)
                {
                    IEnumerable<IFeatureCategory> categories = _scheme.GetCategories();
                    if (categories != null)
                    {
                        if (categories.Count() > 0)
                        {

                            categories.First().Symbolizer = value;
                            defaultExisted = true;
                        }
                    }
                }
                if(defaultExisted == false) _featureSymbolizer = value;
               
               
            }
        }


        

        /// <summary>
        /// Gets or sets the shared characteristics to use with the selected features.
        /// </summary>
        [Category("Symbology"), Description("Gets or sets a collection of feature characteristics for this layer."),
        ShallowCopy]
        public virtual IFeatureSymbolizer SelectionSymbolizer
        {
            get 
            {
                if (_scheme != null)
                {
                    IEnumerable<IFeatureCategory> categories = _scheme.GetCategories();
                    if (categories != null)
                    {
                        if (categories.Count() > 0)
                        {
                            return categories.First().SelectionSymbolizer;
                        }
                    }
                }
                return _selectionFeatureSymbolizer;
            }
            set 
            {
                value.SetParentItem(this);
                bool defaultExisted = false;
                if (_scheme != null)
                {
                    IEnumerable<IFeatureCategory> categories = _scheme.GetCategories();
                    if (categories != null)
                    {
                        if (categories.Count() > 0)
                        {

                            categories.First().SelectionSymbolizer = value;
                            defaultExisted = true;
                        }
                    }
                }
                if (defaultExisted == false) _selectionFeatureSymbolizer = value;
                
            }
        }



        /// <summary>
        /// Occurs as a new featureset is being assigned to this layer
        /// </summary>
        protected virtual void OnHandleFeaturesetEvents(IFeatureSet featureSet)
        {
            if (featureSet == null) return;
            DataSet.VerticesInvalidated += DataSetVerticesInvalidated;
            DataSet.FeatureAdded += DataSetFeatureAdded;
            DataSet.FeatureRemoved += DataSetFeatureRemoved;
        }

        void DataSetFeatureRemoved(object sender, FeatureEventArgs e)
        {
            _drawingFilter.DrawnStates.Remove(e.Feature);
        }

        void DataSetFeatureAdded(object sender, FeatureEventArgs e)
        {
            if (_drawingFilter == null) return;
            if (_drawingFilter.DrawnStates == null) return;
            _drawingFilter.DrawnStates.Add(e.Feature, new DrawnState(Symbology.GetCategories().First(), false, 0, true));
        }

      

     

        /// <summary>
        /// Unwires event handlers for the specified featureset.
        /// </summary>
        /// <param name="featureSet"></param>
        protected virtual void OnIgnoreFeaturesetEvents(IFeatureSet featureSet)
        {
            if (featureSet == null) return;
            DataSet.VerticesInvalidated -= DataSetVerticesInvalidated;
            DataSet.FeatureAdded -= DataSetFeatureAdded;
            DataSet.FeatureRemoved -= DataSetFeatureRemoved;

        }

       

        /// <summary>
        /// Gets an InverseSelection class that allows the user to cycle through all the unselected features with
        /// a foreach method, even if the features are in many categories.
        /// </summary>
        [Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility.Hidden)]
        public IFilterCollection UnSelectedFeatures
        {
            get { return _unselectedFeatures; }
        }

        /// <summary>
        /// Gets the dictionary of extents that is calculated from the categories.  This is calculated one time,
        /// when the scheme is applied, and then the cached value is used to help drawing symbols that
        /// are modified by the categorical boundaries.
        /// </summary>
        [Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility.Hidden)]
        public IDictionary<IFeatureCategory, IEnvelope> CategoryExtents
        {
            get { return _categoryExtents; }
        }

       

        #endregion

        #region Protected Methods

        

        /// <summary>
        /// This calculates the extent for the category and caches it in the extents collection
        /// </summary>
        /// <param name="category"></param>
        protected virtual IEnvelope CalculateCategoryExtent(IFeatureCategory category)
        {
            IDictionary<IFeature, IDrawnState> features = _drawingFilter.DrawnStates;
            IEnvelope env = new Envelope();
            foreach (IFeature f in DataSet.Features)
            {
                if (category == features[f].SchemeCategory)
                {
                    env.ExpandToInclude(f.Envelope);
                }
            }
            if (_categoryExtents.Keys.Contains(category))
            {
                _categoryExtents[category] = env;
            }
            else
            {
                _categoryExtents.Add(category, env);
            }
            return env;
        }

        /// <summary>
        /// This method cycles through all the Categories in the scheme and creates a new
        /// category.  
        /// </summary>
        /// <param name="scheme">The scheme to apply</param>
        protected virtual void OnApplyScheme(IFeatureScheme scheme)
        {
            _drawingFilter.ApplyScheme(scheme);
            _categoryExtents.Clear();
            OnSchemeApplied();
            OnItemChanged(this);
        }

       

        /// <summary>
        /// This fires the scheme applied event after the scheme has been altered
        /// </summary>
        protected virtual void OnSchemeApplied()
        {
            if(SchemeApplied != null)SchemeApplied(this, new EventArgs());
        }

        /// <summary>
        /// Occurs during a copy operation and handles removing surplus event handlers
        /// </summary>
        /// <param name="copy"></param>
        protected override void OnCopy(Descriptor copy)
        {
            // Remove event handlers from the copy (since Memberwise clone also clones handlers.)
            FeatureLayer flCopy = copy as FeatureLayer;
            if (flCopy == null) return;
            if(flCopy.ViewAttributes != null)
            {
                foreach (var handler in flCopy.ViewAttributes.GetInvocationList())
                {
                    flCopy.ViewAttributes -= (HandledEventHandler) handler;
                }
            }
            if(flCopy.LabelSetup != null)
            {
                foreach (var handler in flCopy.LabelSetup.GetInvocationList())
                {
                    flCopy.LabelSetup -= (HandledEventHandler) handler;
                }
            }
            if(flCopy.SnapShotTaken != null)
            {
                foreach (var handler in flCopy.SnapShotTaken.GetInvocationList())
                {
                    flCopy.SnapShotTaken -= (EventHandler<SnapShotEventArgs>) handler;
                }
            }
            if(flCopy.SchemeApplied != null)
            {
                foreach (var handler in flCopy.SchemeApplied.GetInvocationList())
                {
                    flCopy.SchemeApplied -= (EventHandler) handler;
                }
            }


            base.OnCopy(copy);
        }

        /// <summary>
        /// A default method to generate a label layer.
        /// </summary>
        protected virtual void OnCreateLabels()
        {
            _labelLayer = new LabelLayer();
        }

        /// <summary>
        /// Handles the situation for exporting the layer as a new source.
        /// </summary>
        protected override void OnExportData()
        {
            ExportFeature frmExport = new ExportFeature();
            frmExport.Filename = DataSet.Filename;
            if (frmExport.ShowDialog() != DialogResult.OK) return;
            if (frmExport.FeaturesIndex == 0)
            {
                DataSet.SaveAs(frmExport.Filename, true);
            }
            else if (frmExport.FeaturesIndex == 1)
            {
                FeatureSet fs = SelectedFeatures.ToFeatureSet();
                fs.SaveAs(frmExport.Filename, true);
            }
            else if (frmExport.FeaturesIndex == 2)
            {
                List<IFeature> features = DataSet.Select(MapFrame.Extents);
                FeatureSet fs = new FeatureSet(features);
                if (fs.Features.Count == 0)
                {
                    fs.CopyTableSchema(DataSet);
                }
                fs.SaveAs(frmExport.Filename, true);               
            }
            AddToMapDialog dlgAddLayer = new AddToMapDialog();
            if (dlgAddLayer.ShowDialog() != DialogResult.OK) return;
            if (dlgAddLayer.AddLayer == false) return;
            IFeatureLayer newLayer = OpenFile(frmExport.Filename) as IFeatureLayer;
            IGroup parent = GetParentItem() as IGroup;
            if (parent != null)
            {
                int index = parent.Layers.IndexOf(this);
                if (newLayer != null)
                {
                    parent.Layers.Insert(index + 1, newLayer);
                }
            }
        }

        /// <summary>
        /// Occurs before the label setup dialog is shown.  If handled is set to true,
        /// then the dialog will not be shown.
        /// </summary>
        /// <param name="e">A HandledEventArgs parameter</param>
        protected virtual void OnLabelSetup(HandledEventArgs e)
        {
            if (LabelSetup != null) LabelSetup(this, e);
        }

        

       

        /// <summary>
        /// Fires teh SnapShotTaken event.  This can be overridden in order to modify the bitmap returned etc.
        /// </summary>
        /// <param name="e"></param>
        protected virtual void OnSnapShotTaken(Bitmap e)
        {
            if(SnapShotTaken != null)SnapShotTaken(this, new SnapShotEventArgs(e));
        }

        /// <summary>
        /// Occurs before attributes are about to be viewed.  Overriding this
        /// allows that to be handled, and if e.Handled is true, this class
        /// won't show the attributes.
        /// </summary>
        /// <param name="e">A HandledEventArgs</param>
        protected virtual void OnViewAttributes(HandledEventArgs e)
        {
            if (ViewAttributes != null)
            {
                ViewAttributes(this, e);
            }
        }


        #endregion


        #region EventHandlers

        private void LabelSetupClick(object sender, EventArgs e)
        {
            HandledEventArgs result = new HandledEventArgs(false);
            OnLabelSetup(result);
            if (result.Handled) return;

            if (_labelLayer == null)
            {
                OnCreateLabels();
                ShowLabels = true;
            }
            _labelDialog.Layer = _labelLayer.Copy();
            _labelDialog.Show();

        }

        private void ViewAttributesClick(object sender, EventArgs e)
        {
            ShowAttributes();
            
        }


       

       

        #endregion

        #region Private Methods

       


        #endregion

        #region Static Methods

       

        #endregion

    }


}
