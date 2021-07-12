#pragma once

#include "IFeature.h"
#include "../Enums.h"
#include "ShapeType.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class IFeatureSet; } }
namespace TopoGraphicxGIS { ref class ShapeRange; }
namespace TopoGraphicxGIS { namespace Data { ref class IFeature; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/28/2009 12:00:28 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Linq;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Data
	{
		/// <summary>
		/// A generic vector feature that has the geometry and data components but no drawing information
		/// </summary>
		[ToolboxItem(false)]
		public ref class Feature : IFeature
		{

			#pragma region Private Variables
		private:
			IBasicGeometry ^_basicGeometry;
			DataRow ^_dataRow;
			IEnvelope ^_envelope;
			int _recordNumber = 0;
			IFeatureSet ^_parentFeatureSet;
			Int64 _offset = 0;
			int _contentLength = 0;
			CacheTypes _envelopSource = safe_cast<CacheTypes>(0);
			ShapeTypes _shapeType = safe_cast<ShapeTypes>(0);
			int _numParts = 0;
			CacheTypes _numPartsSource = safe_cast<CacheTypes>(0);
			ShapeRange ^_shapeIndex;

			/// <summary>
			/// Gets or sets the column to use when sorting lists of features.
			/// If this is set to a column not in the field, the FID is used instead.
			/// This should be assigned before attempting to sort features.  Because
			/// this is static, it only has to be set once, and will affect
			/// all the individual comparisions until it is set differently.
			/// </summary>
		public:
			static String ^ComparisonField;

			#pragma endregion 

			#pragma region Constructors

			/// <summary>
			/// Creates a feature from a geometry
			/// </summary>
			/// <param name="geometry">The geometry to turn into a feature</param>
			Feature(IBasicGeometry ^geometry);

			/// <summary>
			/// This constructor allows the creation of a feature but will automatically
			/// add the feature to the parent featureset.
			/// </summary>
			/// <param name="geometry">The IBasicGeometry to use for this feature</param>
			/// <param name="parent">The IFeatureSet to add this feature to.</param>
			Feature(IBasicGeometry ^geometry, IFeatureSet ^parent);

			/// <summary>
			/// The FID comparison will be very slow, so this should only be used
			/// if the ComparisonField property is set.  This will allow sorting
			/// features based on their data-row attributes.  The data rows
			/// do not have to be identical, as long as both contain a column
			/// with the comparison field.
			/// </summary>
			/// <param name="other">The other IFeature to compare to.</param>
			/// <returns>An integer that controls the sorting based on the values for the specified field name.</returns>
			virtual int CompareTo(IFeature ^other) sealed = IComparable<IFeature>::CompareTo;



			/// <summary>
			/// Constructs a new Feature
			/// </summary>
			Feature();

			/// <summary>
			/// Creates a new instance of a feature, by specifying the feature type enumeration and a
			/// set of coordinates that can be either a list or an array as long as it is enumerable.
			/// </summary>
			/// <param name="featureType">The feature type</param>
			/// <param name="coordinates">The coordinates to pass</param>
			Feature(FeatureTypes ^featureType, IEnumerable<Coordinate^> ^coordinates);


			/// <summary>
			/// This returns itself as the first geometry
			/// </summary>
			/// <returns>An IBasicGeometry interface</returns>
			/// <exception cref="IndexOutOfRangeException">Index cannot be less than 0 or greater than 1</exception>
			IBasicGeometry ^GetBasicGeometryN(int index);

			#pragma endregion

			#pragma region Methods





			/// <summary>
			/// Copies this feature, creating an independant, but identical feature.
			/// </summary>
			/// <returns></returns>
			Feature ^Copy();
			/// <summary>
			/// Creates a deep copy of this feature.
			/// </summary>
			/// <returns>Returns a deep copy of this feature as an IFeature</returns>
			virtual IFeature ^IFeature_Copy() sealed = IFeature::Copy;


			/// <summary>
			/// This uses the field names to copy attribute values from the source to this feature.
			/// Even if columns are missing or if there are extra columns, this method should work.
			/// </summary>
			/// <param name="source">The IFeature source to copy attributes from.</param>
			virtual void CopyAttributes(IFeature ^source) sealed;


			/// <summary>
			/// Creates a deep copy of this feature.
			/// </summary>
			/// <returns>Returns a deep copy of this feature as an object</returns>
			virtual Object ^Clone() sealed = ICloneable::Clone;

			/// <summary>
			/// Occurs during the cloning process and this method also duplicates the envelope and basic geometry.
			/// </summary>
			/// <param name="copy">The feature being copied</param>
		protected:
			virtual void OnCopy(Feature ^copy);

			/// <summary>
			/// Forces the geometry to update its envelope, and then updates the cached envelope of the feature.
			/// </summary>
		public:
			void UpdateEnvelope();

			/// <summary>
			/// Creates a new GML string describing the location of this point
			/// </summary>
			/// <returns>A String representing the Geographic Markup Language version of this point</returns>
			virtual String ^ExportToGML();


			/// <summary>
			/// Returns the Well-known Binary representation of this <c>Geometry</c>.
			/// For a definition of the Well-known Binary format, see the OpenGIS Simple
			/// Features Specification.
			/// </summary>
			/// <returns>The Well-known Binary representation of this <c>Geometry</c>.</returns>
			virtual array<Byte> ^ToBinary();

			#pragma endregion

			/// <summary>
			/// Gets or sets a valid IBasicGeometry associated with the data elements of this feature.
			/// This will be enough geometry information to cast into a full fledged geometry
			/// that can be used in coordination with TopoGraphicxGIS.Analysis
			/// </summary>
			property IBasicGeometry ^BasicGeometry
			{
				virtual IBasicGeometry ^get();
				virtual void set(IBasicGeometry ^value);
			}




			/// <summary>
			/// If the geometry for this shape was loaded from a file, this contains the size
			/// of this shape in 16-bit words as per the ESRI Shapefile specification.
			/// </summary>
			property int ContentLength
			{
				virtual int get() sealed;
				virtual void set(int value) sealed;
			}

			/// <summary>
			/// Returns an array of coordinates corresponding to the basic feature.
			/// </summary>
			property IList<Coordinate^> ^Coordinates
			{
				virtual IList<Coordinate^> ^get();
				virtual void set(IList<Coordinate^> ^value);
			}

			/// <summary>
			/// Gets the datarow containing all the attributes related to this geometry.
			/// This will query the parent feature layer's data table by FID and then
			/// cache the value locally.  If no parent feature layer exists, then
			/// this is meaningless.  You should create a new Feature by doing
			/// FeatureLayer.Features.Add(), which will return a new Feature.
			/// </summary>
			property DataRow ^DataRow
			{
				virtual DataRow ^get();
				virtual void set(DataRow ^value);
			}

			/// <summary>
			/// This is an envelope, but specified by the file, not by calculating from the geometry.
			/// To obtain a calculated envelope, calling the DynamicEnvelope() 
			/// </summary>
			property IEnvelope ^Envelope
			{
				virtual IEnvelope ^get();
				virtual void set(IEnvelope ^value);
			}

			/// <summary>
			/// Gets or sets a TopoGraphicxGIS.Data.CacheTypes enumeration specifying whether the Envelope property
			/// returns a cached value in this object or is retrieved directly from the geometry.  The
			/// initial case for Shapefiles is to use a cache.  Setting the envelope assumes that you 
			/// are going to use a cached value and will set this to Cached.  Setting this to Dynamic
			/// will cause the Envelope property to reference the geometry.
			/// </summary>
			property CacheTypes EnvelopeSource
			{
				virtual CacheTypes get();
				virtual void set(CacheTypes value);
			}




			/// <summary>
			/// Returns either Point, Polygon or Line
			/// </summary>
			property FeatureTypes ^FeatureType
			{
				FeatureTypes ^get();
			}


			/// <summary>
			/// Gets the key that is associated with this feature.  This returns -1 if
			/// this feature is not a member of a feature layer.
			/// </summary>
			property int FID
			{
				virtual int get();
			}


			/// <summary>
			/// Shows the type of geometry for this feature
			/// </summary>
			property String ^GeometryType
			{
				virtual String ^get();
			}




			/// <summary>
			/// Returns the NumGeometries in the BasicGeometry of this feature
			/// </summary>
			property int NumGeometries
			{
				virtual int get();

			}


			/// <summary>
			/// Gets or sets the integer number of parts associated with this feature.
			/// Setting this will set a cached value on the feature that is separate
			/// from the geometry and set the NumParts to Cached.
			/// </summary>
			property int NumParts
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets a TopoGraphicxGIS.Data.CacheTypes enumeration.  If the value
			/// is dynamic, then NumParts will be read from the geometry on this feature.
			/// If it is cached, then the value is separate from the geometry.
			/// </summary>
			property CacheTypes NumPartsSource
			{
				CacheTypes get();
				void set(CacheTypes value);
			}

			/// <summary>
			/// Gets the integer number of points associated with features.
			/// </summary>
			property int NumPoints
			{
				virtual int get();
			}




			/// <summary>
			/// An index value that is saved in some file formats.
			/// </summary>
			property int RecordNumber
			{
				virtual int get() sealed;
				virtual void set(int value) sealed;
			}



			/// <summary>
			/// This specifies the offset, if any in the data file
			/// </summary>
			property Int64 Offset
			{
				Int64 get();
			protected:
				void set(Int64 value);
			}

			/// <summary>
			/// Gets a reference to the IFeatureLayer that contains this item.
			/// </summary>
			property IFeatureSet ^ParentFeatureSet
			{
				virtual IFeatureSet ^get();
				virtual void set(IFeatureSet ^value);
			}

			/// <summary>
			/// When a shape is loaded from a Shapefile, this will identify whether M or Z values are used
			/// and whether or not the shape is null.
			/// </summary>
			property ShapeTypes ShapeType
			{
				virtual ShapeTypes get() sealed;
				virtual void set(ShapeTypes value) sealed;
			}

			/// <summary>
			/// This is simply a quick access to the Vertices list for this specific
			/// feature.  If the Vertices have not yet been defined, this will be null.
			/// </summary>
			property ShapeRange ^ShapeIndex
			{
				virtual ShapeRange ^get() sealed;
				virtual void set(ShapeRange ^value) sealed;
			}


		};
	}
}
