#pragma once

#include "DataSet.h"
#include "IFeatureSet.h"
#include "../CoordinateTypes.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class FeatureEventArgs; } }
namespace TopoGraphicxGIS { namespace Data { ref class IFeatureList; } }
namespace TopoGraphicxGIS { ref class ShapeRange; }
namespace TopoGraphicxGIS { namespace Data { ref class IFeature; } }
namespace TopoGraphicxGIS { namespace Data { ref class IFeatureSet; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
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
// The Original Code is TopoGraphicxGIS.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Projections;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Data
	{
		/// <summary>
		/// Rather than being an uninstantiable base class, this is a "router" class that will
		/// make decisions based on the file extension or whatever being used and decide the best
		/// IFeatureSet that matches the specifications.
		/// </summary>
		public ref class FeatureSet : DataSet, IFeatureSet
		{

			#pragma region Events
			/// <summary>
			/// Occurs when the vertices are invalidated, encouraging a re-draw
			/// </summary>
		public:
			virtual event EventHandler ^VerticesInvalidated;

			/// <summary>
			/// Occurs when a new feature is added to the list
			/// </summary>
			virtual event EventHandler<FeatureEventArgs^> ^FeatureAdded;

			/// <summary>
			/// Occurs when a feature is removed from the list.
			/// </summary>
			virtual event EventHandler<FeatureEventArgs^> ^FeatureRemoved;


			#pragma endregion

			#pragma region Variables


		private:
			IEnvelope ^_envelope;

			FeatureTypes ^_featureType;

			IProgressHandler ^_progressHandler;

			ProgressMeter ^_progressMeter;

			DataTable ^_dataTable;

			String ^_filename;

			IFeatureList ^_features;

			List<ShapeRange^> ^_shapeIndices;

			array<array<double>^> ^_vertices;

			bool _verticesAreValid = false;

			CoordinateTypes _coordinateType = safe_cast<CoordinateTypes>(0);

			Dictionary<DataRow^, IFeature^> ^_featureLookup;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// This doesn't do anything exactly because there is no file-specific information yet
			/// </summary>
		public:
			FeatureSet();

			/// <summary>
			/// Creates a new FeatureSet
			/// </summary>
			/// <param name="featureType">The Feature type like point, line or polygon</param>
			FeatureSet(FeatureTypes ^featureType);

			/// <summary>
			/// Creates a new FeatureSet using a given list of IFeatures.
			/// This will copy the existing features, rather than removing
			/// them from their parent feature set.
			/// </summary>
			/// <param name="inFeatures">The list of IFeatures</param>
			FeatureSet(IList<IFeature^> ^inFeatures);

		private:
			void DataTableRowDeleted(Object ^sender, DataRowChangeEventArgs ^e);

			/// <summary>
			/// Generates a new feature, adds it to the features and returns the value.
			/// </summary>
			/// <returns>The feature that was added to this featureset</returns>
		public:
			virtual IFeature ^AddFeature(IBasicGeometry ^geometry) sealed;




		private:
			void Configure();

			void FeaturesFeatureRemoved(Object ^sender, FeatureEventArgs ^e);

			void FeaturesFeatureAdded(Object ^sender, FeatureEventArgs ^e);



			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Given a datarow, this will return the associated feature.  This FeatureSet
			/// uses an internal dictionary, so that even if the items are re-ordered
			/// or have new members inserted, this lookup will still work.
			/// </summary>
			/// <param name="row">The DataRow for which to obtaind the feature</param>
			/// <returns>The feature to obtain that is associated with the specified data row.</returns>
		public:
			virtual IFeature ^FeatureFromRow(DataRow ^row) sealed;

			/// <summary>
			/// Copies all the features from the specified featureset.  
			/// </summary>
			/// <param name="source">The source IFeatureSet to copy features from.</param>
			/// <param name="copyAttributes">Boolean, true if the attributes should be copied as well.  If this is true,
			/// and the attributes are not loaded, a FillAttributes call will be made.</param>
			virtual void CopyFeatures(IFeatureSet ^source, bool copyAttributes) sealed;

			/// <summary>
			/// Copies only the names and types of the attribute fields, without copying any of the attributes or features.
			/// </summary>
			/// <param name="source">The source featureSet to obtain the schema from.</param>
			virtual void CopyTableSchema(IFeatureSet ^source) sealed;
			/// <summary>
			/// Copies the table schema (column names/data types)
			/// from a DatatTable, but doesn't copy any values.
			/// </summary>
			/// <param name="sourceTable">The table to obtain schema from.</param>
			void CopyTableSchema(DataTable ^sourceTable);

			/// <summary>
			/// Retrieves a subset using exclusively the features matching the specified values.
			/// </summary>
			/// <param name="indices">An integer list of indices to copy into the new FeatureSet</param>
			/// <returns>A FeatureSet with the new items.</returns>
			FeatureSet ^CopySubset(List<int> ^indices);
			virtual IFeatureSet ^IFeatureSet_CopySubset(List<int> ^indices) sealed = IFeatureSet::CopySubset;

			/// <summary>
			/// Copies the subset of specified features to create a new featureset that is restricted to
			/// just the members specified.
			/// </summary>
			/// <param name="filterExpression">The string expression to test.</param>
			/// <returns>A FeatureSet that has members that only match the specified members.</returns>
		private:
			FeatureSet ^CopySubset(String ^filterExpression);
		public:
			virtual IFeatureSet ^IFeatureSet_CopySubset(String ^filterExpression) sealed = IFeatureSet::CopySubset;


			/// <summary>
			/// Obtains the list of feature indices that match the specified filter expression.
			/// </summary>
			/// <param name="filterExpression">The filter expression to find features for.</param>
			/// <returns>The list of integers that are the FIDs of the specified values.</returns>
			virtual List<int> ^Find(String ^filterExpression) sealed;

			/// <summary>
			/// Launches a data dialog that allows the user to choose data.
			/// </summary>
			virtual void Open();

			/// <summary>
			/// This attempts to open the specified file as a valid IFeatureSet.  This will require that
			/// the default data manager can work with the file format at runtime.
			/// </summary>
			/// <param name="filename">The string filename for this featureset.</param>
			void Open(String ^filename);


			/// <summary>
			/// This instructs the default data manager to launch an open file dialog with the filter set to VectorReadFilter
			/// </summary>
			/// <returns></returns>
			static IFeatureSet ^OpenFile();

			/// <summary>
			/// This will return the correct feature type by reading the filename.
			/// </summary>
			/// <param name="filename">A string specifying the file with the extension .shp to open.</param>
			/// <returns>A correct featureSet which is exclusively for reading the .shp data</returns>
			static IFeatureSet ^OpenFile(String ^filename);

			/// <summary>
			/// Generates a new FeatuerSet, if possible, from the specified filename.
			/// </summary>
			/// <param name="filename">The string filename to attempt to load into a new FeatureSet.</param>
			/// <param name="progressHandler">An IProgressHandler for progress messages</param>
			static IFeatureSet ^OpenFile(String ^filename, IProgressHandler ^progressHandler);

			/// <summary>
			/// Instructs the shapefile to read all the attributes from the file.
			/// This may also be a cue to read values from a database.
			/// </summary>
			virtual void FillAttributes();

			/// <summary>
			/// Instructs the shapefile to read all the attributes from the file.
			/// This may also be a cue to read values from a database.
			/// </summary>
			virtual void FillAttributes(IProgressHandler ^progressHandler);

			/// <summary>
			/// This method simply invalidates the cached envelope, forcing a recalculation based on the current geometries.
			/// </summary>
			void InvalidateEnvelope();

			/// <summary>
			/// This forces the vertex initialization.
			/// </summary>
			virtual void InitializeVertices() sealed;

			/// <summary>
			/// Switches a boolean so that the next time that the vertices are requested,
			/// they must be re-calculated from the feature coordinates.
			/// </summary>
			/// <remarks>This only affects reading values from the Vertices cache</remarks>
			virtual void InvalidateVertices() sealed;


			/// <summary>
			/// If this feature layer has a datasource, it will simply invoke the save method for that
			/// datasource.
			/// </summary>
			/// <exception cref="System.ApplicationException">The datasource or filename has not yet been specified for this layer.</exception>
			/// <exception cref="System.NotSupportedException">The specified extension is not currently supported.</exception>
			virtual void Save() sealed;

			/// <summary>
			/// Saves a datasource to the file.
			/// </summary>
			/// <param name="filename">The string filename location to save to</param>
			/// <param name="overwrite">Boolean, if this is true then it will overwrite a file of the existing name.</param>
			/// <exception cref="System.ApplicationException">A file of that name already exists and overwrite was set to false</exception>
			/// <exception cref="System.NotSupportedException">The specified extension is not currently supported.</exception>
			virtual void SaveAs(String ^filename, bool overwrite);

			/// <summary>
			/// returns only the features that have envelopes that
			/// intersect with the specified envelope.
			/// </summary>
			/// <param name="region">The specified region to test for intersect with</param>
			/// <returns>A List of the IFeature elements that are contained in this region</returns>
			virtual List<IFeature^> ^Select(IEnvelope ^region);

			/// <summary>
			/// returns only the features that have envelopes that
			/// intersect with the specified envelope.
			/// </summary>
			/// <param name="region">The specified region to test for intersect with</param>
			/// <param name="affectedRegion">This returns the geographic extents that contains the modified contents.</param>
			/// <returns>A List of the IFeature elements that are contained in this region</returns>
			virtual List<IFeature^> ^Select(IEnvelope ^region, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedRegion);



			/// <summary>
			/// Selects using a string filter expression to obtain the desired features.
			/// Field names should be in square brackets.  Alternately, if the field name of [FID]
			/// is used, then it will use the row index instead if no FID field is found.
			/// </summary>
			/// <param name="filterExpression">The features to return.</param>
			/// <returns>The list of desired features.</returns>
			virtual List<IFeature^> ^SelectByAttribute(String ^filterExpression);

			/// <summary>
			/// Adds the FID values as a field called FID, but only if the FID field
			/// does not already exist
			/// </summary>
			virtual void AddFid() sealed;

			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets or sets the coordinate type across the entire featureset.
			/// </summary>
			property CoordinateTypes CoordinateType
			{
				virtual CoordinateTypes get() sealed;
				virtual void set(CoordinateTypes value) sealed;

			}

			/// <summary>
			/// DataTable is the System.Data.DataTable for all the attributes of this FeatureSet.
			/// This will call FillAttributes if it is accessed and that has not yet been called.
			/// </summary>
			property DataTable ^DataTable
			{
				virtual DataTable ^get();
			protected:
				virtual void set(DataTable ^value);
			}

			/// <summary>
			/// Allows the wiring of event handlers related to the data table.
			/// </summary>
			/// <param name="dataTable"></param>
		protected:
			virtual void OnDataTableIncluded(DataTable ^dataTable);

			/// <summary>
			/// Allows the un-wiring of event handlers related to the data table.
			/// </summary>
			/// <param name="dataTable"></param>
			virtual void OnDataTableExcluded(DataTable ^dataTable);

			/// <summary>
			/// Returns the bounding envelope that contains all
			/// the features for the entire featureset
			/// </summary>
		public:
			property IEnvelope ^Envelope
			{
				virtual IEnvelope ^get();
			protected:
				virtual void set(IEnvelope ^value);
			}

			/// <summary>
			/// A list of the features in this layer
			/// </summary>
			property IFeatureList ^Features
			{
				virtual IFeatureList ^get();
			protected:
				virtual void set(IFeatureList ^value);
			}

			/// <summary>
			/// Occurs when removing the feature list, allowing events to be disconnected
			/// </summary>
			/// <param name="features"></param>
		protected:
			virtual void OnExcludeFeatures(IFeatureList ^features);

			/// <summary>
			/// Occurs when setting the feature list, allowing events to be connected
			/// </summary>
			/// <param name="features"></param>
			virtual void OnIncludeFeatures(IFeatureList ^features);

			/// <summary>
			/// Reprojects all of the in-ram vertices of this featureset.
			/// This will also update the projection to be the specified projection.
			/// </summary>
			/// <param name="targetProjection">The projection information to reproject the coordinates to.</param>
		public:
			virtual void Reproject(ProjectionInfo ^targetProjection) sealed;

			/// <summary>
			/// After changing coordinates, this will force the re-calculation of envelopes on a feature
			/// level as well as on the featureset level.
			/// </summary>
			void UpdateEnvelopes();


			/// <summary>
			/// Gets the feature lookup table itself.
			/// </summary>
			property Dictionary<DataRow^, IFeature^> ^FeatureLookup
			{
				virtual Dictionary<DataRow^, IFeature^> ^get() sealed;
			}

			/// <summary>
			/// Gets or sets an enumeration specifying whether this 
			/// featureset contains Lines, Points, Polygons or an 
			/// unspecified type.
			/// </summary>
			property FeatureTypes ^FeatureType
			{
				virtual FeatureTypes ^get() sealed;
				virtual void set(FeatureTypes ^value) sealed;

			}



			/// <summary>
			/// Many file formats do not permit multiple layers.  In such cases, no datasource
			/// is needed, and the feature layer can specify a filename to work with directly.
			/// Exceptions will be thrown if the filename specified is not one of the valid
			/// formats that supports single layer files.
			/// </summary>
			[Serialize("Filename", ConstructorArgumentIndex = 0)]
			property String ^Filename
			{
				virtual String ^get();
				virtual void set(String ^value);
			}



			/// <summary>
			/// Gets or sets the progress handler to use for methods called by this featureset.
			/// Setting this resets the progress meter to work with the new handler.
			/// </summary>
			property IProgressHandler ^ProgressHandler
			{
				virtual IProgressHandler ^get();
				virtual void set(IProgressHandler ^value);
			}

			/// <summary>
			/// Gets or sets a progress meter that is directly connected to the progress handler
			/// </summary>
		protected:
			property ProgressMeter ^ProgressMeter
			{
				virtual ProgressMeter ^get();
				virtual void set(ProgressMeter ^value);
			}



			/// <summary>
			/// These specifically allow the user to make sense of the Vertices array.  These are 
			/// fast acting sealed classes and are not meant to be overridden or support clever
			/// new implementations.
			/// </summary>
		public:
			property List<ShapeRange^> ^ShapeIndices
			{
				List<ShapeRange^> ^get();
			}

			/// <summary>
			/// Gets a double array.  This can drastically speed up data access by bypassing the
			/// property accessors to get the values.  However, to get the benefit, you should
			/// use double[][] myVertices = myFeatureSet.Vertice, and then access the values
			/// directly from myVertices, rather than accessing FeatureSet.Vertices[12] directly.
			/// </summary>
			property array<array<double>^> ^Vertices
			{
				virtual array<array<double>^> ^get() sealed;
			protected:
				virtual void set(array<array<double>^> ^value) sealed;
			}

			/// <summary>
			/// Gets a boolean that indicates whether or not the InvalidateVertices has been called
			/// more recently than the cached vertex array has been built.
			/// </summary>
			property bool VerticesAreValid
			{
				virtual bool get() sealed;
			}

			#pragma endregion

			/// <summary>
			/// Gets or sets the internal dataset, specifically as an IFeatureSet
			/// </summary>
		protected:
			property IFeatureSet ^InternalDataSet
			{
				IFeatureSet ^get() new;
				void set(IFeatureSet ^value) new;
			}

			/// <summary>
			/// Fires the VerticesInvalidated event
			/// </summary>
			virtual void OnVerticesInvalidated();

			/// <summary>
			/// This forces the cached vertices array to be copied back to the individual X and Y values of the coordinates themselves.
			/// </summary>
		private:
			void UpdateCoordinates();




			/// <summary>
			/// Occurs when the vertices are being re-calculated.
			/// </summary>
		protected:
			virtual void OnInitializeVertices();







		};
	}
}
