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
// The Original Code is MapWindow.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using System;
using System.Collections.Generic;
using System.Data;
using MapWindow.Geometries;
using MapWindow.Main;
using MapWindow.Projections;
using MapWindow.Serialization;

namespace MapWindow.Data
{
    /// <summary>
    /// Rather than being an uninstantiable base class, this is a "router" class that will
    /// make decisions based on the file extension or whatever being used and decide the best
    /// IFeatureSet that matches the specifications.
    /// </summary>
    public class FeatureSet: DataSet, IFeatureSet
    {

        #region Events
        /// <summary>
        /// Occurs when the vertices are invalidated, encouraging a re-draw
        /// </summary>
        public event EventHandler VerticesInvalidated;

        /// <summary>
        /// Occurs when a new feature is added to the list
        /// </summary>
        public event EventHandler<FeatureEventArgs> FeatureAdded;

        /// <summary>
        /// Occurs when a feature is removed from the list.
        /// </summary>
        public event EventHandler<FeatureEventArgs> FeatureRemoved;
        

        #endregion

        #region Variables


        private IEnvelope _envelope;

        private FeatureTypes _featureType;

        private IProgressHandler _progressHandler;

        private ProgressMeter _progressMeter;

        private DataTable _dataTable;

        private string _filename;

        IFeatureList _features;

        private List<ShapeRange> _shapeIndices;
        
        private double[][] _vertices;

        private bool _verticesAreValid;

        private CoordinateTypes _coordinateType;

        private Dictionary<DataRow, IFeature> _featureLookup;
       

        #endregion

        #region Constructors

        /// <summary>
        /// This doesn't do anything exactly because there is no file-specific information yet
        /// </summary>
        public FeatureSet()
        {
            Configure();
        }

        /// <summary>
        /// Creates a new FeatureSet
        /// </summary>
        /// <param name="featureType">The Feature type like point, line or polygon</param>
        public FeatureSet(FeatureTypes featureType) : this()
        {
            _featureType = featureType;
        }

        /// <summary>
        /// Creates a new FeatureSet using a given list of IFeatures.
        /// This will copy the existing features, rather than removing
        /// them from their parent feature set.
        /// </summary>
        /// <param name="inFeatures">The list of IFeatures</param>
        public FeatureSet(IList<IFeature> inFeatures)
        {
           
            _progressHandler = Components.DataManager.DefaultDataManager.ProgressHandler;
            _progressMeter = new ProgressMeter(_progressHandler);
            _dataTable = new DataTable();
            _dataTable.RowDeleted += DataTableRowDeleted;
            if (inFeatures.Count > 0)
            {
                FeatureType = inFeatures[0].FeatureType;
            }
            _features = new FeatureList(this);
            if (inFeatures.Count > 0)
            {
                if (inFeatures[0].ParentFeatureSet != null)
                {
                    CopyTableSchema(inFeatures[0].ParentFeatureSet);
                }
                else
                {
                    if (inFeatures[0].DataRow != null)
                    {
                        CopyTableSchema(inFeatures[0].DataRow.Table);
                    }
                }
                _features.SuspendEvents(); 
                foreach (IFeature f in inFeatures)
                {
                    IFeature myFeature = f.Copy();
                    _features.Add(myFeature);
                }
                _features.ResumeEvents();
            }
        }

        void DataTableRowDeleted(object sender, DataRowChangeEventArgs e)
        {
            Features.Remove(_featureLookup[e.Row]);
            _featureLookup.Remove(e.Row);
        }

        /// <summary>
        /// Generates a new feature, adds it to the features and returns the value.
        /// </summary>
        /// <returns>The feature that was added to this featureset</returns>
        public IFeature AddFeature(IBasicGeometry geometry)
        {
            IFeature f = new Feature(geometry, this);
            return f;
        }


   

        private void Configure()
        {
            _featureLookup = new Dictionary<DataRow, IFeature>();
            _progressHandler = Components.DataManager.DefaultDataManager.ProgressHandler;
            _progressMeter = new ProgressMeter(_progressHandler);
            _features = new FeatureList(this);
            _features.FeatureAdded += FeaturesFeatureAdded;
            _features.FeatureRemoved += FeaturesFeatureRemoved;
            _dataTable = new DataTable();
        }

        void FeaturesFeatureRemoved(object sender, FeatureEventArgs e)
        {
            _featureLookup.Remove(e.Feature.DataRow);
            if (FeatureRemoved != null) FeatureRemoved(sender, e);
        }

        void FeaturesFeatureAdded(object sender, FeatureEventArgs e)
        {
            if (e.Feature.DataRow == null) return;
            if(_featureLookup.ContainsKey(e.Feature.DataRow))
            {
                _featureLookup[e.Feature.DataRow] = e.Feature;
            }
            else
            {
                _featureLookup.Add(e.Feature.DataRow, e.Feature);
            }
            if (FeatureAdded != null) FeatureAdded(sender, e);
        }

   

        #endregion

        #region Methods

        /// <summary>
        /// Given a datarow, this will return the associated feature.  This FeatureSet
        /// uses an internal dictionary, so that even if the items are re-ordered
        /// or have new members inserted, this lookup will still work.
        /// </summary>
        /// <param name="row">The DataRow for which to obtaind the feature</param>
        /// <returns>The feature to obtain that is associated with the specified data row.</returns>
        public IFeature FeatureFromRow(DataRow row)
        {
            return _featureLookup[row];
        }

        /// <summary>
        /// Copies all the features from the specified featureset.  
        /// </summary>
        /// <param name="source">The source IFeatureSet to copy features from.</param>
        /// <param name="copyAttributes">Boolean, true if the attributes should be copied as well.  If this is true,
        /// and the attributes are not loaded, a FillAttributes call will be made.</param>
        public void CopyFeatures(IFeatureSet source, bool copyAttributes)
        {
            
            foreach(DataColumn dc in source.DataTable.Columns)
            {
                if(dc != null)
                {
                    DataColumn outCol = new DataColumn(dc.ColumnName, dc.DataType, dc.Expression, dc.ColumnMapping);
                    Field fld = new Field(outCol);
                    DataTable.Columns.Add(fld);
                }
            }
            Features.SuspendEvents();
            foreach (IFeature f in source.Features)
            {
                IFeature copy = AddFeature(f.BasicGeometry);
                if (copyAttributes)
                {
                    for (int col = 0; col < source.DataTable.Columns.Count; col++)
                    {
                        copy.DataRow[col] = f.DataRow[col];
                    }
                }
            }
            Features.ResumeEvents();
        }

        /// <summary>
        /// Copies only the names and types of the attribute fields, without copying any of the attributes or features.
        /// </summary>
        /// <param name="source">The source featureSet to obtain the schema from.</param>
        public void CopyTableSchema(IFeatureSet source)
        {
            DataTable.Columns.Clear();
            DataTable dt = source.DataTable;
            foreach (DataColumn dc in dt.Columns)
            {
                if (dc != null)
                {
                    DataColumn outCol = new DataColumn(dc.ColumnName, dc.DataType, dc.Expression, dc.ColumnMapping);
                    Field fld = new Field(outCol);
                    DataTable.Columns.Add(fld);
                }
            }
        }
        /// <summary>
        /// Copies the table schema (column names/data types)
        /// from a DatatTable, but doesn't copy any values.
        /// </summary>
        /// <param name="sourceTable">The table to obtain schema from.</param>
        public void CopyTableSchema(DataTable sourceTable)
        {
            DataTable.Columns.Clear();
            foreach (DataColumn dc in sourceTable.Columns)
            {
                if (dc != null)
                {
                    DataColumn outCol = new DataColumn(dc.ColumnName, dc.DataType, dc.Expression, dc.ColumnMapping);
                    Field fld = new Field(outCol);
                    DataTable.Columns.Add(fld);
                }
            }
        }

        /// <summary>
        /// Retrieves a subset using exclusively the features matching the specified values.
        /// </summary>
        /// <param name="indices">An integer list of indices to copy into the new FeatureSet</param>
        /// <returns>A FeatureSet with the new items.</returns>
        public FeatureSet CopySubset(List<int> indices)
        {
            FeatureSet copy = MemberwiseClone() as FeatureSet;
            if (copy == null) return null;
            copy.Features = new FeatureList(copy);
            foreach (int row in indices)
            {
                copy.Features.Add(Features[row]);
            }
            copy.InvalidateEnvelope(); // the new set will likely have a different envelope bounds
            return copy;
            
        }
        IFeatureSet IFeatureSet.CopySubset(List<int> indices)
        {
            return CopySubset(indices);
        }

        /// <summary>
        /// Copies the subset of specified features to create a new featureset that is restricted to
        /// just the members specified.
        /// </summary>
        /// <param name="filterExpression">The string expression to test.</param>
        /// <returns>A FeatureSet that has members that only match the specified members.</returns>
        FeatureSet CopySubset(string filterExpression)
        {
            return CopySubset(Find(filterExpression));
        }
        IFeatureSet IFeatureSet.CopySubset(string filterExpression)
        {
            return CopySubset(filterExpression);
        }


        /// <summary>
        /// Obtains the list of feature indices that match the specified filter expression.
        /// </summary>
        /// <param name="filterExpression">The filter expression to find features for.</param>
        /// <returns>The list of integers that are the FIDs of the specified values.</returns>
        public List<int> Find(string filterExpression)
        {
            List<int> result = new List<int>();
            DataRow[] hits = _dataTable.Select(filterExpression);
            foreach (DataRow dr in hits)
            {
                result.Add(_dataTable.Rows.IndexOf(dr));
            }
            return result;
        }

        /// <summary>
        /// Launches a data dialog that allows the user to choose data.
        /// </summary>
        public virtual void Open()
        {
            InternalDataSet = Components.DataManager.DefaultDataManager.OpenVector();
        }

        /// <summary>
        /// This attempts to open the specified file as a valid IFeatureSet.  This will require that
        /// the default data manager can work with the file format at runtime.
        /// </summary>
        /// <param name="filename">The string filename for this featureset.</param>
        public void Open(string filename)
        {
            InternalDataSet = Components.DataManager.DefaultDataManager.OpenVector(filename, true, _progressHandler);
        }


        /// <summary>
        /// This instructs the default data manager to launch an open file dialog with the filter set to VectorReadFilter
        /// </summary>
        /// <returns></returns>
        public static IFeatureSet OpenFile()
        {
            return Components.DataManager.DefaultDataManager.OpenVector();
        }

        /// <summary>
        /// This will return the correct feature type by reading the filename.
        /// </summary>
        /// <param name="filename">A string specifying the file with the extension .shp to open.</param>
        /// <returns>A correct featureSet which is exclusively for reading the .shp data</returns>
        public static IFeatureSet OpenFile(string filename)
        {
            return Components.DataManager.DefaultDataManager.OpenFile(filename) as IFeatureSet;
        }

        /// <summary>
        /// Generates a new FeatuerSet, if possible, from the specified filename.
        /// </summary>
        /// <param name="filename">The string filename to attempt to load into a new FeatureSet.</param>
        /// <param name="progressHandler">An IProgressHandler for progress messages</param>
        public static IFeatureSet OpenFile(string filename, IProgressHandler progressHandler)
        {
            return Components.DataManager.DefaultDataManager.OpenFile(filename, true, progressHandler) as IFeatureSet;
            
        }

        /// <summary>
        /// Instructs the shapefile to read all the attributes from the file.
        /// This may also be a cue to read values from a database.
        /// </summary>
        public virtual void FillAttributes()
        {
            FillAttributes(_progressHandler);
        }

        /// <summary>
        /// Instructs the shapefile to read all the attributes from the file.
        /// This may also be a cue to read values from a database.
        /// </summary>
        public virtual void FillAttributes(IProgressHandler progressHandler)
        {
            // Not supported at this level
            if (InternalDataSet != null) InternalDataSet.FillAttributes();
        }

        /// <summary>
        /// This method simply invalidates the cached envelope, forcing a recalculation based on the current geometries.
        /// </summary>
        public void InvalidateEnvelope()
        {
            _envelope = null;
            
        }

        /// <summary>
        /// This forces the vertex initialization.
        /// </summary>
        public void InitializeVertices()
        {
            OnInitializeVertices();
        }

        /// <summary>
        /// Switches a boolean so that the next time that the vertices are requested,
        /// they must be re-calculated from the feature coordinates.
        /// </summary>
        /// <remarks>This only affects reading values from the Vertices cache</remarks>
        public void InvalidateVertices()
        {
            _verticesAreValid = false;
            OnVerticesInvalidated();
        }


        /// <summary>
        /// If this feature layer has a datasource, it will simply invoke the save method for that
        /// datasource.
        /// </summary>
        /// <exception cref="System.ApplicationException">The datasource or filename has not yet been specified for this layer.</exception>
        /// <exception cref="System.NotSupportedException">The specified extension is not currently supported.</exception>
        public void Save()
        {
            SaveAs(Filename, true);
        }

        /// <summary>
        /// Saves a datasource to the file.
        /// </summary>
        /// <param name="filename">The string filename location to save to</param>
        /// <param name="overwrite">Boolean, if this is true then it will overwrite a file of the existing name.</param>
        /// <exception cref="System.ApplicationException">A file of that name already exists and overwrite was set to false</exception>
        /// <exception cref="System.NotSupportedException">The specified extension is not currently supported.</exception>
        public virtual void SaveAs(string filename, bool overwrite)
        {
            if (InternalDataSet != null)
            {
                InternalDataSet.SaveAs(filename, overwrite);
            }
            else
            {
                if (FeatureType == FeatureTypes.Unspecified)
                {
                    if (Features.Count > 0)
                    {
                        FeatureType = Features[0].FeatureType;
                    }
                }
                IFeatureSet result = Components.DataManager.DefaultDataManager.CreateVector(filename, FeatureType, ProgressHandler);
                result.CopyFeatures(this, true);
                result.Save();
            }
        }

        /// <summary>
        /// returns only the features that have envelopes that
        /// intersect with the specified envelope.
        /// </summary>
        /// <param name="region">The specified region to test for intersect with</param>
        /// <returns>A List of the IFeature elements that are contained in this region</returns>
        public virtual List<IFeature> Select(IEnvelope region)
        {
            IEnvelope ignoreMe;
            return Select(region, out ignoreMe);
        }

        /// <summary>
        /// returns only the features that have envelopes that
        /// intersect with the specified envelope.
        /// </summary>
        /// <param name="region">The specified region to test for intersect with</param>
        /// <param name="affectedRegion">This returns the geographic extents that contains the modified contents.</param>
        /// <returns>A List of the IFeature elements that are contained in this region</returns>
        public virtual List<IFeature> Select(IEnvelope region, out IEnvelope affectedRegion)
        {
            affectedRegion = new Envelope();
            List<IFeature> result = new List<IFeature>();
            foreach (IFeature feature in Features)
            {
                if (!feature.Envelope.Intersects(region)) continue;
                result.Add(feature);
                affectedRegion.ExpandToInclude(feature.Envelope);
            }
            return result;

        }

       

        /// <summary>
        /// Selects using a string filter expression to obtain the desired features.
        /// Field names should be in square brackets.  Alternately, if the field name of [FID]
        /// is used, then it will use the row index instead if no FID field is found.
        /// </summary>
        /// <param name="filterExpression">The features to return.</param>
        /// <returns>The list of desired features.</returns>
        public virtual List<IFeature> SelectByAttribute(string filterExpression)
        {
            List<IFeature> result = new List<IFeature>();
            DataTable dt = DataTable;
            bool isTemp = false;
            if(filterExpression != null)
            {
                if (filterExpression.Contains("[FID]") && DataTable.Columns.Contains("FID") == false)
                {
                    AddFid();
                    isTemp = true;
                }
            }
           
            DataRow[] rows = dt.Select(filterExpression);
            if(FeatureLookup != null)
            {
                foreach (DataRow dr in rows)
                {
                    result.Add(FeatureLookup[dr]);
                }
                
            }
           
            if(isTemp)dt.Columns.Remove("FID");
            return result;
        }

        /// <summary>
        /// Adds the FID values as a field called FID, but only if the FID field
        /// does not already exist
        /// </summary>
        public void AddFid()
        {
            DataTable dt = DataTable;
            if (dt.Columns.Contains("FID")) return;
            dt.Columns.Add("FID", typeof (int));
            for(int i = 0; i < dt.Rows.Count; i++)
            {
                dt.Rows[i]["FID"] = i;
            }
        }
        
        #endregion


        #region Properties

        /// <summary>
        /// Gets or sets the coordinate type across the entire featureset.
        /// </summary>
        public CoordinateTypes CoordinateType
        {
            get { return _coordinateType; }
            set
            {
                _coordinateType = value;

            }

        }

        /// <summary>
        /// DataTable is the System.Data.DataTable for all the attributes of this FeatureSet.
        /// This will call FillAttributes if it is accessed and that has not yet been called.
        /// </summary>
        public virtual DataTable DataTable
        {
            get 
            {
                if (InternalDataSet != null) return InternalDataSet.DataTable;
                return _dataTable;
            }
            protected set
            {
                OnDataTableExcluded(_dataTable);
                _dataTable = value;
                OnDataTableIncluded(_dataTable);
            }
        }

        /// <summary>
        /// Allows the wiring of event handlers related to the data table.
        /// </summary>
        /// <param name="dataTable"></param>
        protected virtual void OnDataTableIncluded(DataTable dataTable)
        {
            if (dataTable != null) dataTable.RowDeleted += DataTableRowDeleted;
        }

        /// <summary>
        /// Allows the un-wiring of event handlers related to the data table.
        /// </summary>
        /// <param name="dataTable"></param>
        protected virtual void OnDataTableExcluded(DataTable dataTable)
        {
            if (dataTable != null) dataTable.RowDeleted -= DataTableRowDeleted;
        }

        /// <summary>
        /// Returns the bounding envelope that contains all
        /// the features for the entire featureset
        /// </summary>
        public virtual IEnvelope Envelope
        {
            get
            {
                if (InternalDataSet != null)
                {
                    return InternalDataSet.Envelope;
                }
                
                if (_envelope == null)
                {
                    _envelope = new Envelope();
                    if (Features != null && Features.Count > 0)
                    {
                        
                        for (int shp = 0; shp < Features.Count; shp++)
                        {
                            _envelope.ExpandToInclude(Features[shp].Envelope);

                        }
                    }
              
                }
                return _envelope;
            }
            protected set
            {
                _envelope = value;
            }
        }

        /// <summary>
        /// A list of the features in this layer
        /// </summary>
        public virtual IFeatureList Features
        {
            get 
            {
                if (InternalDataSet != null) return InternalDataSet.Features; 
                return _features;
            }
            protected set
            {
                OnExcludeFeatures(_features);
                _features = value;
                
            }
        }

        /// <summary>
        /// Occurs when removing the feature list, allowing events to be disconnected
        /// </summary>
        /// <param name="features"></param>
        protected virtual void OnExcludeFeatures(IFeatureList features)
        {
            if (_features == null) return;
            _features.FeatureAdded -= FeaturesFeatureAdded;
            _features.FeatureRemoved -= FeaturesFeatureRemoved;
        }

        /// <summary>
        /// Occurs when setting the feature list, allowing events to be connected
        /// </summary>
        /// <param name="features"></param>
        protected virtual void OnIncludeFeatures(IFeatureList features)
        {
            if (_features == null) return;
            _features.FeatureAdded += FeaturesFeatureAdded;
            _features.FeatureRemoved += FeaturesFeatureRemoved;
        }

        /// <summary>
        /// Reprojects all of the in-ram vertices of this featureset.
        /// This will also update the projection to be the specified projection.
        /// </summary>
        /// <param name="targetProjection">The projection information to reproject the coordinates to.</param>
        public void Reproject(ProjectionInfo targetProjection)
        {
            if(InternalDataSet != null)InternalDataSet.Reproject(targetProjection);
            Projections.Reproject.ReprojectPoints(Vertices, Projection, targetProjection, 0, Vertices.Length);
            UpdateCoordinates();
            UpdateEnvelopes();

        }

        /// <summary>
        /// After changing coordinates, this will force the re-calculation of envelopes on a feature
        /// level as well as on the featureset level.
        /// </summary>
        public void UpdateEnvelopes()
        {
            _envelope = new Envelope();
            if (Features == null || Features.Count <= 0) return;
            for (int shp = 0; shp < Features.Count; shp++)
            {
                Features[shp].UpdateEnvelope();
                _envelope.ExpandToInclude(Features[shp].Envelope);

            }
        }

    
        /// <summary>
        /// Gets the feature lookup table itself.
        /// </summary>
        public Dictionary<DataRow, IFeature> FeatureLookup
        {
            get
            {
                if(InternalDataSet != null)
                {
                    return InternalDataSet.FeatureLookup;
                }
                return _featureLookup;
            }
        }

        /// <summary>
        /// Gets or sets an enumeration specifying whether this 
        /// featureset contains Lines, Points, Polygons or an 
        /// unspecified type.
        /// </summary>
        public FeatureTypes FeatureType
        {
            get 
            {
                if (InternalDataSet != null)
                {
                    return InternalDataSet.FeatureType;
                }
                return _featureType;
            }
            set 
            {
                if (InternalDataSet != null)
                {
                    InternalDataSet.FeatureType = value;
                    return;
                }
                _featureType = value;
            }
            
        }

     

        /// <summary>
        /// Many file formats do not permit multiple layers.  In such cases, no datasource
        /// is needed, and the feature layer can specify a filename to work with directly.
        /// Exceptions will be thrown if the filename specified is not one of the valid
        /// formats that supports single layer files.
        /// </summary>
		[Serialize("Filename", ConstructorArgumentIndex = 0)]
        public virtual string Filename
        {
            get 
            {
                if (InternalDataSet != null) return InternalDataSet.Filename;
                return _filename;
            }
            set 
            {
                if (InternalDataSet != null)
                {
                    InternalDataSet.Filename = value;
                    return;
                }
                _filename = value;
            }
        }

       

        /// <summary>
        /// Gets or sets the progress handler to use for methods called by this featureset.
        /// Setting this resets the progress meter to work with the new handler.
        /// </summary>
        public virtual IProgressHandler ProgressHandler
        {
            get 
            {
                if (InternalDataSet != null) return InternalDataSet.ProgressHandler;
                return _progressHandler;
            }
            set 
            {
                if (InternalDataSet != null)
                {
                    InternalDataSet.ProgressHandler = value;
                    return;
                }
                _progressHandler = value;
                _progressMeter = new ProgressMeter(_progressHandler);
            }
        }

        /// <summary>
        /// Gets or sets a progress meter that is directly connected to the progress handler
        /// </summary>
        protected virtual ProgressMeter ProgressMeter
        {
            get { return _progressMeter; }
            set { _progressMeter = value; }
        }

    

        /// <summary>
        /// These specifically allow the user to make sense of the Vertices array.  These are 
        /// fast acting sealed classes and are not meant to be overridden or support clever
        /// new implementations.
        /// </summary>
        public List<ShapeRange> ShapeIndices
        {
            get 
            {
                if (_shapeIndices == null) OnInitializeVertices();
                return _shapeIndices;
            }
        }

        /// <summary>
        /// Gets a double array.  This can drastically speed up data access by bypassing the
        /// property accessors to get the values.  However, to get the benefit, you should
        /// use double[][] myVertices = myFeatureSet.Vertice, and then access the values
        /// directly from myVertices, rather than accessing FeatureSet.Vertices[12] directly.
        /// </summary>
        public double[][] Vertices
        {
            get 
            {
                if(InternalDataSet != null)
                {
                    return InternalDataSet.Vertices;
                }
                if (_verticesAreValid == false)
                {
                    OnInitializeVertices();
                }
                return _vertices;
            }
            protected set { _vertices = value; }
        }

        /// <summary>
        /// Gets a boolean that indicates whether or not the InvalidateVertices has been called
        /// more recently than the cached vertex array has been built.
        /// </summary>
        public bool VerticesAreValid
        {
            get
            {
                if(InternalDataSet != null)
                {
                    return InternalDataSet.VerticesAreValid;
                }
                return _verticesAreValid;
            }
        }

        #endregion

        /// <summary>
        /// Gets or sets the internal dataset, specifically as an IFeatureSet
        /// </summary>
        protected new IFeatureSet InternalDataSet
        {
            get { return base.InternalDataSet as IFeatureSet; }
            set { base.InternalDataSet = value; }
        }

        /// <summary>
        /// Fires the VerticesInvalidated event
        /// </summary>
        protected virtual void OnVerticesInvalidated()
        {
            if (VerticesInvalidated != null) VerticesInvalidated(this, new EventArgs());
        }

        /// <summary>
        /// This forces the cached vertices array to be copied back to the individual X and Y values of the coordinates themselves.
        /// </summary>
        private void UpdateCoordinates()
        {
            int i = 0;
            foreach (IFeature f in _features)
            {
                IList<Coordinate> coords = f.Coordinates; // this should be all the coordinates, for all parts of the geometry.

                if (coords == null) continue;
                foreach (Coordinate c in coords)
                {
                    c.X = _vertices[i][0];
                    c.Y = _vertices[i][1];
                    i++;
                }
            }
        }

        


        /// <summary>
        /// Occurs when the vertices are being re-calculated.
        /// </summary>
        protected virtual void OnInitializeVertices()
        {
            int count = 0;
            foreach (IFeature f in _features)
            {
                count += f.NumPoints;
            }
            _vertices = new double[count][];
            int i = 0;
            foreach(IFeature f in _features)
            {
                IList<Coordinate> coords = f.Coordinates; // this should be all the coordinates, for all parts of the geometry.

                if (coords == null) continue;
                foreach (Coordinate c in coords)
                {
                    _vertices[i] = c.ToArray();
                    // vertexValues.Add(c.Values); // essentially add a reference pointer to the internal array of values
                    i++;
                }
            }
            //_vertices = vertexValues.ToArray(); // not sure, but I bet arrays a smidge faster at indexed access than lists

             
            _shapeIndices = new List<ShapeRange>();
            int vIndex = 0;
            for(int shp = 0; shp < _features.Count; shp++) 
            {
                IFeature f = _features[shp];
                

                ShapeRange shx = new ShapeRange(_vertices, vIndex);
                shx.NumVertices = f.NumPoints;
                _shapeIndices.Add(shx);
                f.ShapeIndex = shx;
               
                // for simplicity in looping, there is always at least one part. 
                // That way, the shape range can be ignored and the parts loop used instead.
                shx.Parts = new List<PartRange>();
                for (int part = 0; part < f.NumGeometries; part++)
                {
                    PartRange prtx = new PartRange(_vertices, vIndex);
                    prtx.NumVertices = f.GetBasicGeometryN(part).NumPoints;
                    shx.Parts.Add(prtx);
                    
                    IBasicPolygon bp = f.GetBasicGeometryN(part) as IBasicPolygon;
                    if (bp != null && bp.NumHoles > 0)
                    {
                        // The part range should be adjusted to no longer include the holes
                        prtx.NumVertices = bp.Shell.NumPoints;
                        prtx.Holes = new List<HoleRange>(); // unlike parts, holes might have zero members.
                     
                        vIndex += bp.Shell.NumPoints; // Account for the Shell
                        foreach (var hole in bp.Holes)
                        {
                            HoleRange holex = new HoleRange(_vertices, vIndex);
                            holex.NumVertices = hole.NumPoints;
                            prtx.Holes.Add(holex);
                            vIndex += hole.NumPoints;
                        }
                       
                    }
                    else
                    {
                        // This is not a polygon, so just add the number of points.
                        vIndex += f.GetBasicGeometryN(part).NumPoints;
                    }

                }

            }
           // _vertices = vertexValues.ToArray();
            _verticesAreValid = true;
        }

      

     



    }
}
