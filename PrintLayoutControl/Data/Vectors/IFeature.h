#pragma once

#include "../Enums.h"
#include "ShapeType.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class IFeatureSet; } }
namespace TopoGraphicxGIS { ref class ShapeRange; }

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
// The Original Code is TopoGraphicxGIS.dll for the TopoGraphicxGIS 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Data
	{
		/// <summary>
		/// A feature doesn't need to be abstract because the geometry is generic and the other
		/// properties are all the same.  It supports IRenderable so that even if you don't 
		/// know what type of feature this is, you can still tell it to draw itself.  You won't
		/// be able to specify any drawing characteristics from this object however.
		/// </summary>
		public interface class IFeature : IBasicGeometry, IComparable<IFeature^>
		{
			/// <summary>
			/// Creates a deep copy of this feature.  the new datarow created will not be connected
			/// to a data table, so it should be added to one.
			/// </summary>
			/// <returns>Returns a deep copy of this feature as an IFeature</returns>
			IFeature ^Copy();


			/// <summary>
			/// This uses the field names to copy attribute values from the source to this feature.
			/// Even if columns are missing or if there are extra columns, this method should work.
			/// </summary>
			/// <param name="source">The IFeature source to copy attributes from.</param>
			void CopyAttributes(IFeature ^source);


			/// <summary>
			/// Gets the datarow containing all the attributes related to this geometry
			/// </summary>
			property System::Data::DataRow ^DataRow{System::Data::DataRow ^get(); void set(System::Data::DataRow ^value);}

			/// <summary>
			/// Gets or sets a valid IBasicGeometry associated with the data elements of this feature.
			/// This will be enough geometry information to cast into a full fledged geometry
			/// that can be used in coordination with TopoGraphicxGIS.Analysis
			/// </summary>
			property IBasicGeometry ^BasicGeometry{IBasicGeometry ^get(); void set(IBasicGeometry ^value);}

			/// <summary>
			/// Gets or sets the content length.  If the geometry for this shape was loaded from a file, this contains the size
			/// of this shape in 16-bit words as per the ESRI Shapefile specification.
			/// </summary>
			property int ContentLength{int get(); void set(int value);}

			/// <summary>
			/// Gets or sets a TopoGraphicxGIS.Data.CacheTypes enumeration specifying whether the Envelope property
			/// returns a cached value in this object or is retrieved directly from the geometry.  The
			/// initial case for Shapefiles is to use a cache.  Setting the envelope assumes that you 
			/// are going to use a cached value and will set this to Cached.  Setting this to Dynamic
			/// will cause the Envelope property to reference the geometry.
			/// </summary>
			property CacheTypes EnvelopeSource{CacheTypes get(); void set(CacheTypes value);}


			/// <summary>
			/// Gets the key that is associated with this feature.  This returns -1 if
			/// this feature is not a member of a feature layer.
			/// </summary>
			property int FID{int get();}


			/// <summary>
			/// Gets a reference to the IFeatureLayer that contains this item.
			/// </summary>
			property IFeatureSet ^ParentFeatureSet{IFeatureSet ^get(); void set(IFeatureSet ^value);}



			/// <summary>
			/// An index value that is saved in some file formats.
			/// </summary>
			property int RecordNumber{int get(); void set(int value);}



			/// <summary>
			/// When a shape is loaded from a Shapefile, this will identify whether M or Z values are used
			/// and whether or not the shape is null.
			/// </summary>
			property ShapeTypes ShapeType{ShapeTypes get(); void set(ShapeTypes value);}

			/// <summary>
			/// This is simply a quick access to the Vertices list for this specific
			/// feature.  If the Vertices have not yet been defined, this will be null.
			/// </summary>
			property ShapeRange ^ShapeIndex{ShapeRange ^get(); void set(ShapeRange ^value);}



		};
	}
}
