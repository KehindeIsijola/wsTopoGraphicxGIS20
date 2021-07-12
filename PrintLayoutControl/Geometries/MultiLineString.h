#pragma once

using namespace System;

#include "GeometryCollection.h"
#include "IMultiLineString.h"
#include "Dimension.h"
#include "Enums.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class IMultiLineString; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IBasicLineString; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryFactory; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IBasicGeometry; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometry; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class ILineString; } }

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
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Analysis::Topology::Operation;
using namespace TopoGraphicxGIS::GeometriesGraph;
using namespace System::Linq;


namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>
		/// Basic implementation of <c>MultiLineString</c>.
		/// </summary>    
		public ref class MultiLineString : GeometryCollection, IMultiLineString
		{
			/// <summary>
			/// Represents an empty <c>MultiLineString</c>.
			/// </summary>
		public:
			static initonly IMultiLineString ^Empty = gcnew MultiLineString();


			/// <summary>
			/// Constructs a multiLineString from the list of IBasicLineStrings, creating new full geometries where necessary.
			/// </summary>
			/// <param name="lineStrings">An IBasicLineString that is either a full IGeometry itself, or will be cast into one by this step</param>
			MultiLineString(IEnumerable<IBasicLineString^> ^lineStrings);

			/// <summary>
			/// Constructs a <c>MultiLineString</c>.
			/// </summary>
			/// <param name="lineStrings">
			/// The <c>LineString</c>s for this <c>MultiLineString</c>,
			/// or <c>null</c> or an empty array to create the empty
			/// point. Elements may be empty <c>LineString</c>s,
			/// but not <c>null</c>s.
			/// </param>
			/// <param name="factory"></param>
			MultiLineString(array<IBasicLineString^> ^lineStrings, IGeometryFactory ^factory);

			/// <summary>
			/// This will attempt to create a new MultiLineString from the specified basic geometry.
			/// </summary>
			/// <param name="inBasicGeometry">A Basic geometry that shoule be a LineString or MultiLineString</param>
			MultiLineString(IBasicGeometry ^inBasicGeometry);

			/// <summary>
			/// This will attempt to create a new MultiLineString from the specified basic geometry.
			/// </summary>
			/// <param name="inBasicGeometry">A Basic geometry that shoule be a LineString or MultiLineString</param>
			/// <param name="inFactory">Any valid Geometry Factory</param>
			MultiLineString(IBasicGeometry ^inBasicGeometry, IGeometryFactory ^inFactory);

			/// <summary>
			/// Constructs a <c>MultiLineString</c>.
			/// </summary>
			/// <param name="lineStrings">
			/// The <c>LineString</c>s for this <c>MultiLineString</c>,
			/// or <c>null</c> or an empty array to create the empty
			/// point. Elements may be empty <c>LineString</c>s,
			/// but not <c>null</c>s.
			/// </param>
			/// <remarks>
			/// For create this <see cref="Geometry"/> is used a standard <see cref="GeometryFactory"/> 
			/// with <see cref="PrecisionModel" /> <c> == </c> <see cref="PrecisionModels.Floating"/>.
			/// </remarks>
			MultiLineString(array<IBasicLineString^> ^lineStrings);

			/// <summary>
			/// Constructor for a MultiLineString that is empty
			/// </summary>
			MultiLineString();
			/// <summary>
			/// 
			/// </summary>
			/// <value></value>
			property Dimensions Dimension
			{
				virtual Dimensions get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			/// <value></value>
			property Dimensions BoundaryDimension
			{
				virtual Dimensions get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			/// <value></value>
			property String ^GeometryType
			{
				virtual String ^get() override;
			}

			/// <summary>
			/// Gets a value indicating whether this instance is closed.
			/// </summary>
			/// <value><c>true</c> if this instance is closed; otherwise, <c>false</c>.</value>
			property bool IsClosed
			{
				virtual bool get();
			}

			/// <summary>
			/// 
			/// </summary>
			/// <value></value>
			property bool IsSimple
			{
				virtual bool get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			/// <value></value>
			property IGeometry ^Boundary
			{
				virtual IGeometry ^get() override;
			}

			/// <summary>
			/// Creates a <see cref="MultiLineString" /> in the reverse order to this object.
			/// Both the order of the component LineStrings
			/// and the order of their coordinate sequences are reversed.
			/// </summary>
			/// <returns>a <see cref="MultiLineString" /> in the reverse order.</returns>
			virtual IMultiLineString ^Reverse();

			/// <summary>
			/// 
			/// </summary>
			/// <param name="other"></param>
			/// <param name="tolerance"></param>
			/// <returns></returns>
			virtual bool EqualsExact(IGeometry ^other, double tolerance) override;

			/// <summary>
			/// Always returns FeatureTypes.Line
			/// </summary>
			property FeatureTypes FeatureType
			{
				virtual FeatureTypes get() override;
			}

			/// <summary>
			/// Gets the ILineString that corresponds to the specified index
			/// </summary>
			/// <param name="index">The integer index to get a linestring</param>
			/// <returns>An ILineString</returns>
			property ILineString ^default[int]
			{
				ILineString ^get(int index) new;
				void set(int index, ILineString ^value) new;
			}

		};
	}
}
