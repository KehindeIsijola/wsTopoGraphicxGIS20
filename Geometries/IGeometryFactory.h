#pragma once

using namespace System;

#include "Enums.h"
#include "PrecisionModel.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class ICoordinateSequenceFactory; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometry; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IPoint; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IBasicLineString; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IMultiLineString; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryCollection; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IMultiPolygon; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IPolygon; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class ILinearRing; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class ICoordinate; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IMultiPoint; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class ILineString; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Interfaces Alpha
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
using namespace System::Collections;
using namespace System::Collections::Generic;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>
		/// Factory for Geometry stuff
		/// </summary>
		public interface class IGeometryFactory
		{

			#pragma region Public Properties

			/// <summary>
			/// Non-static accessor for what should probably be static.
			/// </summary>
			property IGeometryFactory ^Default{IGeometryFactory ^get(); void set(IGeometryFactory ^value);}

			/// <summary>
			/// Floating reference
			/// </summary>
			property IGeometryFactory ^Floating{IGeometryFactory ^get(); void set(IGeometryFactory ^value);}

			/// <summary>
			/// 
			/// </summary>
			property IGeometryFactory ^FloatingSingle{IGeometryFactory ^get(); void set(IGeometryFactory ^value);}

			/// <summary>
			/// 
			/// </summary>
			property int SRID{int get();}

			/// <summary>
			/// 
			/// </summary>
			property PrecisionModels PrecisionModel{PrecisionModels get();}


			#pragma endregion

			/// <summary>
			/// CoordinateSequenceFactory that can manufacture a coordinate sequence
			/// </summary>
			property ICoordinateSequenceFactory ^CoordinateSequenceFactory{ICoordinateSequenceFactory ^get();}
			/// <summary>
			/// Generic constructor that parses a list and tries to form a working 
			/// object that implements TopoGraphicxGIS.Interfaces.IGeometry
			/// </summary>
			/// <param name="geomList">some list of things</param>
			/// <returns>An object that implements TopoGraphicxGIS.Geometries.IGeometry</returns>
			IGeometry ^BuildGeometry(IList ^geomList);

			/// <summary>
			/// Method to produce a point given a coordinate
			/// </summary>
			/// <param name="coord">An object that implements TopoGraphicxGIS.Geometries.ICoordinate</param>
			/// <returns>An object that implements TopoGraphicxGIS.Geometries.IPoint</returns>
			IPoint ^CreatePoint(Coordinate ^coord);


			/// <summary>
			/// Creates a new object that implements TopoGraphicxGIS.Geometries.MultiLineString
			/// given an array of objects that implement TopoGraphicxGIS.Geometries.ILineStringBase
			/// </summary>
			/// <param name="lineStrings">The Array of objects that implement TopoGraphicxGIS.Geometries.IlineStringBase </param>
			/// <returns>A new MultiLineString that implements IMultiLineString</returns>
			IMultiLineString ^CreateMultiLineString(array<IBasicLineString^> ^lineStrings);

			/// <summary>
			/// Creates an object that implements TopoGraphicxGIS.Geometries.IGeometryCollection
			/// from an array of objects that implement TopoGraphicxGIS.Geometries.IGeometry
			/// </summary>
			/// <param name="geometries">An array of objects that implement TopoGraphicxGIS.Geometries.IGeometry</param>
			/// <returns>A new object that implements TopoGraphicxGIS.Geometries.IGeometryCollection</returns>
			IGeometryCollection ^CreateGeometryCollection(array<IGeometry^> ^geometries);

			/// <summary>
			/// Creates an object that implements TopoGraphicxGIS.Geometries.IMultiPolygon from an array of
			/// objects that implement TopoGraphicxGIS.Geometries.IPolygon
			/// </summary>
			/// <param name="polygons">An Array of objects that implement TopoGraphicxGIS.Geometries.IPolygon</param>
			/// <returns>An object that implements TopoGraphicxGIS.Geometries.IMultiPolygon</returns>
			IMultiPolygon ^CreateMultiPolygon(array<IPolygon^> ^polygons);

			/// <summary>
			/// Creates an object that implements TopoGraphicxGIS.Geometries.ILinearRing from an array of TopoGraphicxGIS.Geometries.ICoordinates
			/// </summary>
			/// <param name="coordinates">An array of objects that implement ICoordinate</param>
			/// <returns>An object that implements TopoGraphicxGIS.Geometries.ILinearRing</returns>
			ILinearRing ^CreateLinearRing(IList<Coordinate^> ^coordinates);


			/// <summary>
			/// Creates an object that implements TopoGraphicxGIS.Geometries.IMultiPoint from an array of objects that implement TopoGraphicxGIS.Geometries.ICoordinate
			/// </summary>
			/// <param name="coordinates">An array of objects that implement TopoGraphicxGIS.Geometries.ICoordinate</param>
			/// <returns>An object that implements TopoGraphicxGIS.Geometries.IMultiPoint</returns>
			IMultiPoint ^CreateMultiPoint(IEnumerable<ICoordinate^> ^coordinates);

				/// <summary>
			/// Creates an object that implements TopoGraphicxGIS.Geometries.IMultiPoint from an array of objects that implement TopoGraphicxGIS.Geometries.ICoordinate
			/// </summary>
			/// <param name="coordinates">An array of objects that implement TopoGraphicxGIS.Geometries.ICoordinate</param>
			/// <returns>An object that implements TopoGraphicxGIS.Geometries.IMultiPoint</returns>
			IMultiPoint ^CreateMultiPoint(IEnumerable<Coordinate^> ^coordinates);

			/// <summary>
			/// Creates an object that implements TopoGraphicxGIS.Geometries.ILineString from an array of objects that implement TopoGraphicxGIS.Geometries.ICoordinate
			/// </summary>
			/// <param name="coordinates">An array of objects that implement TopoGraphicxGIS.Geometries.ICoordinate</param>
			/// <returns>A TopoGraphicxGIS.Geometries.ILineString</returns>
			ILineString ^CreateLineString(IList<Coordinate^> ^coordinates);


			/// <summary>
			/// Creates an object that implements TopoGraphicxGIS.Geometries.IGeometry that is a copy
			/// of the specified object that implements TopoGraphicxGIS.Geometries.IGeometry
			/// </summary>
			/// <param name="g">An object that implements TopoGraphicxGIS.Geometries.IGeometry</param>
			/// <returns>An object that implements TopoGraphicxGIS.Geometries.IGeometry</returns>
			IGeometry ^CreateGeometry(IGeometry ^g);

			/// <summary>
			/// Creates an object that implements TopoGraphicxGIS.Geometries.IPolygon given a specified
			/// TopoGraphicxGIS.Geometries.ILinearRing shell and an array of
			/// TopoGraphicxGIS.Geometries.ILinearRing that represent the holes
			/// </summary>
			/// <param name="shell">The outer perimeter of the polygon, represented by an object that implements TopoGraphicxGIS.Geometries.ILinearRing</param>
			/// <param name="holes">The interior holes in the polygon, represented by an array of objects that implements TopoGraphicxGIS.Geometries.ILinearRing</param>
			/// <returns>An object that implements TopoGraphicxGIS.Geometries.IPolygon</returns>
			IPolygon ^CreatePolygon(ILinearRing ^shell, array<ILinearRing^> ^holes);


		};
	}
}
