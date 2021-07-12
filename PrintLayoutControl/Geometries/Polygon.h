#pragma once

#include "Geometry.h"
#include "IPolygon.h"
#include "Enums.h"
#include "Dimension.h"
#include "GeometryFactory.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class ILinearRing; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryFactory; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IBasicPolygon; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class ICoordinateFilter; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryFilter; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryComponentFilter; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class Geometry; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IEnvelope; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometry; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class ILineString; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IBasicLineString; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IPolygon; } }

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
using namespace System::Collections::Generic;
using namespace System::Linq;
using namespace TopoGraphicxGIS::Analysis::Topology::Algorithm;

namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary> 
		/// Represents a linear polygon, which may include holes.
		/// The shell and holes of the polygon are represented by {LinearRing}s.
		/// In a valid polygon, holes may touch the shell or other holes at a single point.
		/// However, no sequence of touching holes may split the polygon into two pieces.
		/// The orientation of the rings in the polygon does not matter.
		/// The shell and holes must conform to the assertions specified in the
		/// <see href="http://www.opengis.org/techno/specs.htm"/> OpenGIS Simple Features Specification for SQL.     
		/// </summary>
		[Serializable]
		public ref class Polygon : Geometry, IPolygon
		{
			#pragma region Private Variables

		private:
			ILinearRing ^_shell;
			array<ILinearRing^> ^_holes;

			#pragma endregion

			#pragma region Constructors

			/* BEGIN ADDED BY MPAUL42: monoGIS team */

			/// <summary>
			/// Constructs a <c>Polygon</c> with the given exterior boundary.
			/// </summary>
			/// <param name="shell">
			/// The outer boundary of the new <c>Polygon</c>,
			/// or <c>null</c> or an empty <c>LinearRing</c> if the empty
			/// polygon is to be created.
			/// </param>
			/// <param name="factory"></param>
		public:
			Polygon(ILinearRing ^shell, IGeometryFactory ^factory);

			/// <summary>
			/// Constructs a <c>Polygon</c> with the given exterior boundary.
			/// </summary>
			/// <param name="shell">
			/// The outer boundary of the new <c>Polygon</c>,
			/// or <c>null</c> or an empty <c>LinearRing</c> if the empty
			/// polygon is to be created.
			/// </param>
			Polygon(ILinearRing ^shell);

			/// <summary>
			/// Generates a new polygon using the default geometry factory from the specified set of coordinates,
			/// where the coordinates will become the polygon shell.
			/// </summary>
			/// <param name="shell">The shell of the polygon expressed as an enumerable collection of ICoordinate</param>
			Polygon(IEnumerable<Coordinate^> ^shell);

			/// <summary>
			/// Initializes a new instance of the Polygon class.
			/// </summary>
			/// <param name="shell">
			/// The outer boundary of the new <c>Polygon</c>,
			/// or <c>null</c> or an empty <c>LinearRing</c> if the empty
			/// point is to be created.
			/// </param>
			/// <param name="holes">
			/// The inner boundaries of the new <c>Polygon</c>
			/// , or <c>null</c> or empty <c>LinearRing</c>s if the empty
			/// point is to be created.
			/// </param>
			/// <remarks>
			/// For create this <see cref="Geometry"/> is used a standard <see cref="GeometryFactory"/> 
			/// with <see cref="PrecisionModel" /> <c> == </c> <see cref="PrecisionModels.Floating"/>.
			/// </remarks>
			Polygon(ILinearRing ^shell, array<ILinearRing^> ^holes);


			/// <summary>
			/// Constructs a <c>Polygon</c> with the given exterior boundary and
			/// interior boundaries.
			/// </summary>       
			/// <param name="inShell">
			/// The outer boundary of the new <c>Polygon</c>,
			/// or <c>null</c> or an empty <c>LinearRing</c> if the empty
			/// point is to be created.
			/// </param>
			/// <param name="inHoles">
			/// The inner boundaries of the new <c>Polygon</c>
			/// , or <c>null</c> or empty <c>LinearRing</c>s if the empty
			/// point is to be created.
			/// </param>
			/// <param name="factory"></param>
			/// <exception cref="PolygonException">Holes must not contain null elements</exception>
			Polygon(ILinearRing ^inShell, array<ILinearRing^> ^inHoles, IGeometryFactory ^factory);

			/// <summary>
			/// Constructor for a polygon
			/// </summary>
			/// <param name="polygonBase">A simpler BasicPolygon to empower with topology functions</param>
			Polygon(IBasicPolygon ^polygonBase);

			#pragma endregion

			#pragma region Methods


			/// <summary>
			/// 
			/// </summary>
			/// <param name="filter"></param>
			virtual void Apply(ICoordinateFilter ^filter) override;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="filter"></param>
			virtual void Apply(IGeometryFilter ^filter) override;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="filter"></param>
			virtual void Apply(IGeometryComponentFilter ^filter) override;

			/// <summary>
			/// Occurs during the copy process and ensures that the shell and holes are all duplicated and not direct references
			/// </summary>
			/// <param name="copy"></param>
		protected:
			virtual void OnCopy(Geometry ^copy) override;




			/// <summary>
			/// 
			/// </summary>
			/// <param name="o"></param>
			/// <returns></returns>
		public:
			virtual int CompareToSameClass(Object ^o) override;



			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
		protected:
			virtual IEnvelope ^ComputeEnvelopeInternal() override;

			/// <summary>
			/// Clears any cached envelopes
			/// </summary>
		public:
			virtual void ClearEnvelope() override;

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			virtual IGeometry ^ConvexHull() override;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="other"></param>
			/// <param name="tolerance"></param>
			/// <returns></returns>
			virtual bool EqualsExact(IGeometry ^other, double tolerance) override;

			/// <summary>
			/// Given the specified test point, this checks each segment, and will
			/// return the closest point on the specified segment.
			/// </summary>
			/// <param name="testPoint">The point to test.</param>
			/// <returns></returns>
			virtual Coordinate ^ClosestPoint(Coordinate ^testPoint) override;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="n"></param>
			/// <returns></returns>
			virtual ILineString ^GetInteriorRingN(int n);


			/// <summary>
			/// 
			/// </summary>
			virtual void Normalize() override;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="ring"></param>
			/// <param name="clockwise"></param>        
		private:
			static void Normalize(ILinearRing ^ring, bool clockwise);

			#pragma endregion

			#pragma region Properties

			/// <summary> 
			/// Returns the area of this <c>Polygon</c>
			/// </summary>
			/// <returns></returns>
		public:
			property double Area
			{
				virtual double get() override;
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
			property Dimensions BoundaryDimension
			{
				virtual Dimensions get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			property Coordinate ^Coordinate
			{
				virtual Coordinate ^get() override;
			}

			/// <summary>
			/// Gets all the coordinates for the polygon.  Setting this assumes that all the coordintes
			/// belong in the shell.
			/// </summary>
			property IList<Coordinate^> ^Coordinates
			{
				virtual IList<Coordinate^> ^get() override;
				virtual void set(IList<Coordinate^> ^value) override;

			}

			/// <summary>
			/// 
			/// </summary>
			property Dimensions Dimension
			{
				virtual Dimensions get() override;
			}

			/// <summary>
			/// This is just the Shell, but modified to work with IBasicPolygon
			/// </summary>
			property IBasicLineString ^ExteriorRing
			{
				virtual IBasicLineString ^get();
			}


			/// <summary>
			/// This will always contain points, even if it is technically empty
			/// </summary>
			property FeatureTypes FeatureType
			{
				virtual FeatureTypes get() override;
			}


			/// <summary>
			/// Specifically returns a Polygon type
			/// </summary>
			property String ^GeometryType
			{
				virtual String ^get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			property array<ILinearRing^> ^Holes
			{
				virtual array<ILinearRing^> ^get() sealed;
				virtual void set(array<ILinearRing^> ^value) sealed;
			}
			// Collections can be arrays or lists
			property ICollection<IBasicLineString^> ^IBasicPolygon_Holes
			{
				virtual ICollection<IBasicLineString^> ^get() sealed = IBasicPolygon::Holes::get;
				virtual void set(ICollection<IBasicLineString^> ^value) sealed = IBasicPolygon::Holes::set;
			}

			/// <summary>
			/// Hole data might actually already be cast appropriately, but it might need to be
			/// converted into an array of linear rings.
			/// </summary>
			/// <param name="holeData"></param>
		private:
			void SetHoles(ICollection<IBasicLineString^> ^holeData);



			/// <summary>
			/// 
			/// </summary>
		public:
			property bool IsEmpty
			{
				virtual bool get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			property bool IsRectangle
			{
				virtual bool get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			property bool IsSimple
			{
				virtual bool get() override;
			}

			/// <summary>
			/// Returns the perimeter of this <c>Polygon</c>.
			/// </summary>
			/// <returns></returns>
			property double Length
			{
				virtual double get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			property int NumHoles
			{
				virtual int get();
			}


			/// <summary>
			/// For polygons, this returns the complete number of points, including all the points
			/// from the outer ring as well as from the interior holes.
			/// </summary>
			property int NumPoints
			{
				virtual int get() override;
			}

			/// <summary>
			/// This returns a full ILinearRing geometry
			/// </summary>
			property ILinearRing ^Shell
			{
				virtual ILinearRing ^get();
				virtual void set(ILinearRing ^value);
			}
			property IBasicLineString ^IBasicPolygon_Shell
			{
				virtual IBasicLineString ^get() sealed = IBasicPolygon::Shell::get;
				virtual void set(IBasicLineString ^value) sealed = IBasicPolygon::Shell::set;
			}

		private:
			void SetShell(IBasicLineString ^basicShell);

			#pragma endregion

			#pragma region Static

			/// <summary>
			/// Represents an empty <c>Polygon</c>.
			/// </summary>
		public:
			static initonly IPolygon ^Empty = (gcnew GeometryFactory())->CreatePolygon(nullptr, nullptr);

			#pragma endregion





		};
	}
}
