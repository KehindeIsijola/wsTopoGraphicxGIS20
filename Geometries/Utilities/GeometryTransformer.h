#pragma once

#include "../Geometry.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometry; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class GeometryFactory; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class ICoordinateSequence; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IPoint; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IMultiPoint; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class ILinearRing; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class ILineString; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IMultiLineString; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IPolygon; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IMultiPolygon; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryCollection; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/  Alternately, you can access an earlier version of this content from
// the Net Topology Suite, which is protected by the GNU Lesser Public License
// http://www.gnu.org/licenses/lgpl.html and the sourcecode for the Net Topology Suite
// can be obtained here: http://sourceforge.net/projects/nts.
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from the Net Topology Suite
//
// The Initial Developer to integrate this code into TopoGraphicxGIS 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		namespace Utilities
		{
			/// <summary>
			/// A framework for processes which transform an input <c>Geometry</c> into
			/// an output <c>Geometry</c>, possibly changing its structure and type(s).
			/// This class is a framework for implementing subclasses
			/// which perform transformations on
			/// various different Geometry subclasses.
			/// It provides an easy way of applying specific transformations
			/// to given point types, while allowing unhandled types to be simply copied.
			/// Also, the framework handles ensuring that if subcomponents change type
			/// the parent geometries types change appropriately to maintain valid structure.
			/// Subclasses will override whichever <c>TransformX</c> methods
			/// they need to to handle particular Geometry types.
			/// A typically usage would be a transformation that may transform Polygons into
			/// Polygons, LineStrings
			/// or Points.  This class would likely need to override the TransformMultiPolygon
			/// method to ensure that if input Polygons change type the result is a GeometryCollection,
			/// not a MultiPolygon.
			/// The default behaviour of this class is to simply recursively transform
			/// each Geometry component into an identical object by copying.
			/// Notice that all <c>TransformX</c> methods may return <c>null</c>,
			/// to avoid creating empty point objects. This will be handled correctly
			/// by the transformer.
			/// The Transform method itself will always
			/// return a point object.
			/// </summary>    
			public ref class GeometryTransformer
			{
				/*
				* Possible extensions:
				* GetParent() method to return immediate parent e.g. of LinearRings in Polygons
				*/

			private:
				IGeometry ^_inputGeom;

				/// <summary>
				/// 
				/// </summary>
				initonly GeometryFactory ^_factory = Geometry::DefaultFactory;

				// these could eventually be exposed to clients
				/// <summary>
				/// <c>true</c> if empty geometries should not be included in the result.
				/// </summary>
				static constexpr bool PruneEmptyGeometry = true;


				/// <summary> 
				/// <c>true</c> if the type of the input should be preserved.
				/// </summary>
				static constexpr bool PreserveType = false;


				/// <summary>
				/// 
				/// </summary>
			public:
				property IGeometry ^InputGeometry
				{
					virtual IGeometry ^get();
				}

				/// <summary>
				/// 
				/// </summary>
				/// <param name="anInputGeom"></param>
				/// <returns></returns>
				virtual IGeometry ^Transform(IGeometry ^anInputGeom);

				/// <summary> 
				/// Convenience method which provides standard way of
				/// creating a <c>CoordinateSequence</c>.
				/// </summary>
				/// <param name="coords">The coordinate array to copy.</param>
				/// <returns>A coordinate sequence for the array.</returns>
			protected:
				virtual ICoordinateSequence ^CreateCoordinateSequence(array<Coordinate^> ^coords);

				/// <summary> 
				/// Convenience method which provides statndard way of copying {CoordinateSequence}s
				/// </summary>
				/// <param name="seq">The sequence to copy.</param>
				/// <returns>A deep copy of the sequence.</returns>
				virtual IList<Coordinate^> ^Copy(IList<Coordinate^> ^seq);

				/// <summary>
				/// 
				/// </summary>
				/// <param name="coords"></param>
				/// <param name="parent"></param>
				/// <returns></returns>
				virtual IList<Coordinate^> ^TransformCoordinates(IList<Coordinate^> ^coords, IGeometry ^parent);



				/// <summary>
				/// 
				/// </summary>
				/// <param name="geom"></param>
				/// <returns></returns>
				virtual IGeometry ^TransformPoint(IPoint ^geom);

				/// <summary>
				/// 
				/// </summary>
				/// <param name="geom"></param>
				/// <returns></returns>
				virtual IGeometry ^TransformMultiPoint(IMultiPoint ^geom);

				/// <summary>
				/// 
				/// </summary>
				/// <param name="geom"></param>
				/// <returns></returns>
				virtual IGeometry ^TransformLinearRing(ILinearRing ^geom);

				/// <summary>
				/// 
				/// </summary>
				/// <param name="geom"></param>
				/// <returns></returns>
				virtual IGeometry ^TransformLineString(ILineString ^geom);

				/// <summary>
				/// 
				/// </summary>
				/// <param name="geom"></param>
				/// <returns></returns>
				virtual IGeometry ^TransformMultiLineString(IMultiLineString ^geom);

				/// <summary>
				/// 
				/// </summary>
				/// <param name="geom"></param>
				/// <param name="parent"></param>
				/// <returns></returns>
				virtual IGeometry ^TransformPolygon(IPolygon ^geom, IGeometry ^parent);

				/// <summary>
				/// 
				/// </summary>
				/// <param name="geom"></param>
				/// <returns></returns>
				virtual IGeometry ^TransformMultiPolygon(IMultiPolygon ^geom);

				/// <summary>
				/// 
				/// </summary>
				/// <param name="geom"></param>
				/// <param name="parent"></param>
				/// <returns></returns>
				virtual IGeometry ^TransformGeometryCollection(IGeometryCollection ^geom, IGeometry ^parent);
			};
		}
	}
}
