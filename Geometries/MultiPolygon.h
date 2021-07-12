#pragma once

#include "GeometryCollection.h"
#include "IMultiPolygon.h"
#include "GeometryFactory.h"
#include "Dimension.h"
#include "Enums.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class IMultiPolygon; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class Polygon; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IBasicPolygon; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IBasicGeometry; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryFactory; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IPolygon; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometry; } }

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

namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>
		/// Basic implementation of <c>MultiPolygon</c>.
		/// </summary>
		[Serializable]
		public ref class MultiPolygon : GeometryCollection, IMultiPolygon
		{
			/// <summary>
			/// Represents an empty <c>MultiPolygon</c>.
			/// </summary>
		public:
			static initonly IMultiPolygon ^Empty = (gcnew GeometryFactory())->CreateMultiPolygon(nullptr);

			/// <summary>
			/// Constructs a <c>MultiPolygon</c>.
			/// </summary>
			/// <param name="polygons">
			/// The <c>Polygon</c>s for this <c>MultiPolygon</c>
			/// , or <c>null</c> or an empty array to create the empty point.
			/// Elements may be empty <c>Polygon</c>s, but not <c>null</c>
			/// s. The polygons must conform to the assertions specified in the 
			/// <see href="http://www.opengis.org/techno/specs.htm"/> OpenGIS Simple Features
			/// Specification for SQL.        
			/// </param>
			/// <remarks>
			/// For create this <see cref="Geometry"/> is used a standard <see cref="GeometryFactory"/> 
			/// with <see cref="PrecisionModel" /> <c> == </c> <see cref="PrecisionModels.Floating"/>.
			/// </remarks>
			MultiPolygon(array<Polygon^> ^polygons);

			/// <summary>
			/// This was added by Ted Dunsford to allow the construction of MultiPolygons
			/// from an array of basic polygon interfaces.
			/// </summary>
			/// <param name="polygons"></param>
			MultiPolygon(array<IBasicPolygon^> ^polygons);


			/// <summary>
			/// This will attempt to create a new MultiPolygon from the specified basic geometry.
			/// </summary>
			/// <param name="inBasicGeometry">A Polygon or MultiPolygon</param>
			MultiPolygon(IBasicGeometry ^inBasicGeometry);

			/// <summary>
			/// This will attempt to create a new MultiPolygon from the specified basic geometry.
			/// </summary>
			/// <param name="inBasicGeometry">A Polygon or MultiPolygon</param>
			/// <param name="inFactory">An implementation of the IGeometryFactory interface</param>
			MultiPolygon(IBasicGeometry ^inBasicGeometry, IGeometryFactory ^inFactory);

			/// <summary>
			/// Constructs a <c>MultiPolygon</c>.
			/// </summary>
			/// <param name="polygons">
			/// The <c>Polygon</c>s for this <c>MultiPolygon</c>
			/// , or <c>null</c> or an empty array to create the empty point.
			/// Elements may be empty <c>Polygon</c>s, but not <c>null</c>
			/// s. The polygons must conform to the assertions specified in the 
			/// <see href="http://www.opengis.org/techno/specs.htm"/> OpenGIS Simple Features
			/// Specification for SQL.        
			/// </param>
			/// <param name="factory"></param>
			MultiPolygon(array<IPolygon^> ^polygons, IGeometryFactory ^factory);

			/// <summary>
			/// Presuming that the specified basic geometry describes a MultiPolygon, this will perform the necessary
			/// casting in order to create a MultiPolygon.  If, in fact, it is only a BasicMultiPolygon, this will
			/// create a new, fully functional MultiPolygon based on the same coordinates.
			/// </summary>
			/// <param name="inGeometry">The IBasicGeometry to turn into a MultiPolygon. </param>
			static IMultiPolygon ^FromBasicGeometry(IBasicGeometry ^inGeometry);



			/// <summary>
			/// 
			/// </summary>
			property Dimensions Dimension
			{
				virtual Dimensions get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			property Dimensions BoundaryDimension
			{
				virtual Dimensions get() override;
			}

			/// <summary>
			/// Always returns "MultiPolygon"
			/// </summary>
			property String ^GeometryType
			{
				virtual String ^get() override;
			}

			/// <summary>
			/// Always Polygon
			/// </summary>
			property FeatureTypes FeatureType
			{
				virtual FeatureTypes get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			property bool IsSimple
			{
				virtual bool get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			property IGeometry ^Boundary
			{
				virtual IGeometry ^get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			/// <param name="other"></param>
			/// <param name="tolerance"></param>
			/// <returns></returns>
			virtual bool EqualsExact(IGeometry ^other, double tolerance) override;


		};
	}
}
