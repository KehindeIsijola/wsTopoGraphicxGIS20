#pragma once

#include "Geometry.h"
#include "GeometryCollection.h"
#include "LinearRing.h"
#include "LineString.h"
#include "MultiLineString.h"
#include "MultiPoint.h"
#include "MultiPolygon.h"
#include "Point.h"
#include "Polygon.h"
#include "Enums.h"
#include "PrecisionModel.h"
#include "Dimension.h"
#include "Envelope.h"
#include "IGeometryComponentFilter.h"


//C# TO C++ CONVERTER NOTE: Forward class declarations:
//namespace TopoGraphicxGIS { namespace Geometries { ref class GeometryFactory; } }
//namespace TopoGraphicxGIS { namespace Geometries { ref class IEnvelope; } }
//namespace TopoGraphicxGIS { namespace Geometries { ref class IBasicGeometry; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class Geometry; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IIntersectionMatrix; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class ICoordinateFilter; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class GeometryFilter; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class GeometryComponentFilter; } }
//namespace TopoGraphicxGIS { namespace Geometries { ref class IPoint; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class GeometryFactory; } }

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
using namespace System::Xml;
//using namespace TopoGraphicxGIS::Analysis::Topology::Algorithm;
//using namespace TopoGraphicxGIS::Analysis::Topology::Operation::Buffer;
//using namespace TopoGraphicxGIS::Analysis::Topology::Operation::Distance;
//using namespace TopoGraphicxGIS::Analysis::Topology::Operation::Overlay;
//using namespace TopoGraphicxGIS::Analysis::Topology::Operation::Predicate;
//using namespace TopoGraphicxGIS::Analysis::Topology::Operation::Relate;
//using namespace TopoGraphicxGIS::Analysis::Topology::Operation::Valid;
//using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;
//using namespace TopoGraphicxGIS::Data::IO;
//using namespace TopoGraphicxGIS::Data::IO::GML2;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>  
		/// Basic implementation of <c>Geometry</c>.
		/// <c>Clone</c> returns a deep copy of the object.
		/// <para>
		/// Binary Predicates: 
		/// Because it is not clear at this time what semantics for spatial
		/// analysis methods involving <c>GeometryCollection</c>s would be useful,
		/// <c>GeometryCollection</c>s are not supported as arguments to binary
		/// predicates (other than <c>ConvexHull</c>) or the <c>Relate</c> method.
		/// </para>
		/// <para>
		/// Set-Theoretic Methods: 
		/// The spatial analysis methods will
		/// return the most specific class possible to represent the result. If the
		/// result is homogeneous, a <c>Point</c>, <c>LineString</c>, or
		/// <c>Polygon</c> will be returned if the result contains a single
		/// element; otherwise, a <c>MultiPoint</c>, <c>MultiLineString</c>,
		/// or <c>MultiPolygon</c> will be returned. If the result is
		/// heterogeneous a <c>GeometryCollection</c> will be returned.
		/// </para>
		/// <para>
		/// Representation of Computed Geometries:  
		/// The SFS states that the result
		/// of a set-theoretic method is the "point-set" result of the usual
		/// set-theoretic definition of the operation (SFS 3.2.21.1). However, there are
		/// sometimes many ways of representing a point set as a <c>Geometry</c>.
		/// The SFS does not specify an unambiguous representation of a given point set
		/// returned from a spatial analysis method. One goal of NTS is to make this
		/// specification precise and unambiguous. NTS will use a canonical form for
		/// <c>Geometry</c>s returned from spatial analysis methods. The canonical
		/// form is a <c>Geometry</c> which is simple and noded:
		/// Simple means that the Geometry returned will be simple according to
		/// the NTS definition of <c>IsSimple</c>.
		/// Noded applies only to overlays involving <c>LineString</c>s. It
		/// means that all intersection points on <c>LineString</c>s will be
		/// present as endpoints of <c>LineString</c>s in the result.
		/// This definition implies that non-simple geometries which are arguments to
		/// spatial analysis methods must be subjected to a line-dissolve process to
		/// ensure that the results are simple.
		/// </para>
		/// <para>
		/// Constructed Points And The Precision Model: 
		/// The results computed by the set-theoretic methods may
		/// contain constructed points which are not present in the input <c>Geometry</c>
		/// s. These new points arise from intersections between line segments in the
		/// edges of the input <c>Geometry</c>s. In the general case it is not
		/// possible to represent constructed points exactly. This is due to the fact
		/// that the coordinates of an intersection point may contain twice as many bits
		/// of precision as the coordinates of the input line segments. In order to
		/// represent these constructed points explicitly, NTS must truncate them to fit
		/// the <c>PrecisionModel</c>. 
		/// Unfortunately, truncating coordinates moves them slightly. Line segments
		/// which would not be coincident in the exact result may become coincident in
		/// the truncated representation. This in turn leads to "topology collapses" --
		/// situations where a computed element has a lower dimension than it would in
		/// the exact result. 
		/// When NTS detects topology collapses during the computation of spatial
		/// analysis methods, it will throw an exception. If possible the exception will
		/// report the location of the collapse. 
		/// </para>
		/// </summary>
		/// <remarks>
		/// <see cref="Object.Equals(Object)" /> and <see cref="Object.GetHashCode" /> are not overridden, so that when two
		/// topologically equal Geometries are added to Collections and Dictionaries, they
		/// remain distinct. This behaviour is desired in many cases.
		/// </remarks>
		[Serializable]
		public ref class Geometry abstract /*: IGeometry*/
		{

			#pragma region Private Variables

		private:
			initonly GeometryFactory ^_factory;
			Object ^_userData;
			Envelope ^_envelope;
			int _srid = 0;

			#pragma endregion


			#pragma region Constructors

			/// <summary>
			/// Creates a sort of default geometry object from the default geometry factory, or creates
			/// a new one if one doesn't exist yet.
			/// </summary>
		protected:
			Geometry();

			/// <summary>
			/// 
			/// </summary>
			/// <param name="factory"></param>
			Geometry(GeometryFactory ^factory);


			#pragma endregion




			/// <summary>
			/// 
			/// </summary>
		private:
			static initonly array<Type^> SortedClasses = gcnew array<Object^> {Point::typeid, MultiPoint::typeid, LineString::typeid, LinearRing::typeid, MultiLineString::typeid, Polygon::typeid, MultiPolygon::typeid, GeometryCollection::typeid};




			/// <summary> 
			/// Gets the factory which contains the context in which this point was created.
			/// </summary>
			/// <returns>The factory for this point.</returns>
		public:
			property GeometryFactory ^Factory
			{
				virtual GeometryFactory ^get() sealed;
			}



			/// <summary> 
			/// Gets/Sets the user data object for this point, if any.
			/// A simple scheme for applications to add their own custom data to a Geometry.
			/// An example use might be to add an object representing a Coordinate Reference System.
			/// notice that user data objects are not present in geometries created by
			/// construction methods.
			/// </summary>
			property Object ^UserData
			{
				virtual Object ^get();
				virtual void set(Object ^value);
			}



			/// <summary>  
			/// Gets/Sets the ID of the Spatial Reference System used by the <c>Geometry</c>. 
			/// NTS supports Spatial Reference System information in the simple way
			/// defined in the SFS. A Spatial Reference System ID (SRID) is present in
			/// each <c>Geometry</c> object. <c>Geometry</c> provides basic
			/// accessor operations for this field, but no others. The SRID is represented
			/// as an integer.
			/// </summary>        
			[Obsolete("deprecated use {getUserData} instead")]
			property int SRID
			{
				virtual int get();
				virtual void set(int value);
			}


			/// <summary>
			/// This is convenient for casting troublesome basic geometries into fully fledged geometries
			/// without having to parse them each time.  It uses the constructors, and effectively the default factory.
			/// </summary>
			/// <param name="geom"></param>
			/// <returns></returns>
			static Geometry ^FromBasicGeometry(IBasicGeometry ^geom);

			/// <summary>
			/// Clarifies which subtype of geometry we are working with
			/// </summary>
			virtual property String ^GeometryType{String ^get() abstract;}

			/// <summary>  
			/// Returns true if the array contains any non-empty <c>Geometry</c>s.
			/// </summary>
			/// <param name="geometries"> an array of <c>Geometry</c>s; no elements may be <c>null</c></param>
			/// <returns>            
			/// <c>true</c> if any of the <c>Geometry</c>s
			/// <c>IsEmpty</c> methods return <c>false</c>.
			/// </returns>
		protected:
			static bool HasNonEmptyElements(array<Geometry^> ^geometries);

			/// <summary>  
			/// Returns true if the array contains any <c>null</c> elements.
			/// </summary>
			/// <param name="array"> an array to validate.</param>
			/// <returns><c>true</c> if any of <c>array</c>s elements are <c>null</c>.</returns>
			static bool HasNullElements(Generic::IEnumerable<IBasicGeometry^> ^array_Renamed);
			static bool HasNullElements(array<Geometry^> ^array_Renamed);

			/// <summary>  
			/// Returns the <c>PrecisionModel</c> used by the <c>Geometry</c>.
			/// </summary>
			/// <returns>    
			/// the specification of the grid of allowable points, for this
			/// <c>Geometry</c> and all other <c>Geometry</c>s.
			/// </returns>
		public:
			property PrecisionModels PrecisionModel
			{
				virtual PrecisionModels get();
			}

			/// <summary>  
			/// Returns a vertex of this <c>Geometry</c>.
			/// </summary>
			/// <returns>    
			/// a Coordinate which is a vertex of this <c>Geometry</c>.
			/// Returns <c>null</c> if this Geometry is empty.
			/// </returns>
			virtual property Coordinate ^Coordinate{Geometries::Coordinate ^get() abstract;}

			/// <summary>  
			/// Returns this <c>Geometry</c> s vertices. If you modify the coordinates
			/// in this array, be sure to call GeometryChanged afterwards.
			/// The <c>Geometry</c>s contained by composite <c>Geometry</c>s
			/// must be Geometry's; that is, they must implement <c>Coordinates</c>.
			/// </summary>
			/// <returns>The vertices of this <c>Geometry</c>.</returns>
			virtual property Generic::IList<Geometries::Coordinate^> ^Coordinates
			{
				Generic::IList<Geometries::Coordinate^> ^get() abstract; 
				void set(Generic::IList<Geometries::Coordinate^> ^value) abstract;
			}

			/// <summary>  
			/// Returns the count of this <c>Geometry</c>s vertices. The <c>Geometry</c>
			/// s contained by composite <c>Geometry</c>s must be
			/// Geometry's; that is, they must implement <c>NumPoints</c>.
			/// </summary>
			/// <returns>The number of vertices in this <c>Geometry</c>.</returns>
			virtual property int NumPoints{int get() abstract;}

			/// <summary>
			/// Returns the number of Geometryes in a GeometryCollection,
			/// or 1, if the geometry is not a collection.
			/// </summary>
			property int NumGeometries
			{
				virtual int get();
			}

			/// <summary>
			/// Returns an element Geometry from a GeometryCollection,
			/// or <code>this</code>, if the geometry is not a collection.
			/// </summary>
			/// <param name="n">The index of the geometry element.</param>
			/// <returns>The n'th geometry contained in this geometry.</returns>
			virtual Geometry ^GetGeometryN(int n);

			/// <summary>
			/// This returns the index'th BasicGeometry where index is between 0 and NumGeometries - 1.
			/// If there is only one geometry, this will return this object.
			/// </summary>
			/// <param name="index">An integer index between 0 and NumGeometries - 1 specifying the basic geometry</param>
			/// <returns>A BasicGeometry representing only the specific sub-geometry specified</returns>
			virtual /*IBasic*/Geometry ^GetBasicGeometryN(int index);

			/// <summary> 
			/// Returns false if the <c>Geometry</c> not simple.
			/// Subclasses provide their own definition of "simple". If
			/// this <c>Geometry</c> is empty, returns <c>true</c>. 
			/// In general, the SFS specifications of simplicity seem to follow the
			/// following rule:
			///  A Geometry is simple if the only self-intersections are at boundary points.
			/// For all empty <c>Geometry</c>s, <c>IsSimple==true</c>.
			/// </summary>
			/// <returns>    
			/// <c>true</c> if this <c>Geometry</c> has any points of
			/// self-tangency, self-intersection or other anomalous points.
			/// </returns>
			virtual property bool IsSimple{bool get() abstract;}

			/// <summary>  
			/// Tests the validity of this <c>Geometry</c>.
			/// Subclasses provide their own definition of "valid".
			/// </summary>
			/// <returns><c>true</c> if this <c>Geometry</c> is valid.</returns>
			property bool IsValid
			{
				virtual bool get();
			}

			/// <summary> 
			/// Returns whether or not the set of points in this <c>Geometry</c> is empty.
			/// </summary>
			/// <returns><c>true</c> if this <c>Geometry</c> equals the empty point.</returns>
			virtual property bool IsEmpty{bool get() abstract;}

			/// <summary>  
			/// Returns the minimum distance between this <c>Geometry</c>
			/// and the <c>Geometry</c> g.
			/// </summary>
			/// <param name="g">The <c>Geometry</c> from which to compute the distance.</param>
			virtual double Distance(Geometry ^g);

			/// <summary> 
			/// Tests whether the distance from this <c>Geometry</c>
			/// to another is less than or equal to a specified value.
			/// </summary>
			/// <param name="geom">the Geometry to check the distance to.</param>
			/// <param name="distance">the distance value to compare.</param>
			/// <returns><c>true</c> if the geometries are less than <c>distance</c> apart.</returns>
			virtual bool IsWithinDistance(Geometry ^geom, double distance);

			/// <summary>  
			/// Returns the area of this <c>Geometry</c>.
			/// Areal Geometries have a non-zero area.
			/// They override this function to compute the area.
			/// Others return 0.0
			/// </summary>
			/// <returns>The area of the Geometry.</returns>
			property double Area
			{
				virtual double get();
			}

			/// <summary> 
			/// Returns the length of this <c>Geometry</c>.
			/// Linear geometries return their length.
			/// Areal geometries return their perimeter.
			/// They override this function to compute the length.
			/// Others return 0.0
			/// </summary>
			/// <returns>The length of the Geometry.</returns>
			property double Length
			{
				virtual double get();
			}



			/// <summary>
			/// Computes an interior point of this <c>Geometry</c>.
			/// An interior point is guaranteed to lie in the interior of the Geometry,
			/// if it possible to calculate such a point exactly. Otherwise,
			/// the point may lie on the boundary of the point.
			/// </summary>
			/// <returns>A <c>Point</c> which is in the interior of this Geometry.</returns>
			property Geometry ^InteriorPoint
			{
				virtual Geometry ^get();
			}

		private:
			Dimensions _dimension = safe_cast<Dimensions>(0);

			/// <summary> 
			/// Returns the dimension of this <c>Geometry</c>.
			/// </summary>
			/// <returns>  
			/// The dimension of the class implementing this interface, whether
			/// or not this object is the empty point.
			/// </returns>
		public:
			property Dimensions Dimension
			{
				virtual Dimensions get();
				virtual void set(Dimensions value);
			}


			/// <summary>
			/// Given the specified test point, this returns the closest point in this geometry.
			/// </summary>
			/// <param name="testPoint"></param>
			/// <returns></returns>
			virtual Geometries::Coordinate ^ClosestPoint(Geometries::Coordinate ^testPoint);


		private:
			Dimensions boundaryDimension = safe_cast<Dimensions>(0);

			/// <summary> 
			/// Returns the dimension of this <c>Geometry</c>s inherent boundary.
			/// </summary>
			/// <returns>    
			/// The dimension of the boundary of the class implementing this
			/// interface, whether or not this object is the empty point. Returns
			/// <c>Dimension.False</c> if the boundary is the empty point.
			/// </returns>
		public:
			property Dimensions BoundaryDimension
			{
				virtual Dimensions get();
				virtual void set(Dimensions value);
			}

			/// <summary>  
			/// Returns this <c>Geometry</c>s bounding box. If this <c>Geometry</c>
			/// is the empty point, returns an empty <c>Point</c>. If the <c>Geometry</c>
			/// is a point, returns a non-empty <c>Point</c>. Otherwise, returns a
			/// <c>Polygon</c> whose points are (minx, miny), (maxx, miny), (maxx,
			/// maxy), (minx, maxy), (minx, miny).
			/// </summary>
			/// <returns>    
			/// An empty <c>Point</c> (for empty <c>Geometry</c>s), a
			/// <c>Point</c> (for <c>Point</c>s) or a <c>Polygon</c>
			/// (in all other cases).
			/// </returns>
			property Geometry ^EnvelopeAsGeometry
			{
				virtual Geometry ^get();
			}

			/// <summary> 
			/// Returns the minimum and maximum x and y values in this <c>Geometry</c>
			/// , or a null <c>Envelope</c> if this <c>Geometry</c> is empty.
			/// </summary>
			/// <returns>    
			/// This <c>Geometry</c>s bounding box; if the <c>Geometry</c>
			/// is empty, <c>Envelope.IsNull</c> will return <c>true</c>.
			/// </returns>
			property Envelope ^EnvelopeInternal
			{
				virtual Envelope ^get();
			}


			/// <summary>
			/// Gets the IEnvelope that contains this geometry
			/// </summary>
			property Envelope ^Envelope
			{
				virtual Geometries::Envelope ^get() sealed;
			}

		private:
			ref class GeometryChangedFilter /*: IGeometryComponentFilter*/
			{
			public:
				virtual void Filter(Geometry ^geom) sealed;
			};

			/// <summary>
			/// Notifies this Geometry that its Coordinates have been changed by an external
			/// party (using a CoordinateFilter, for example). The Geometry will flush
			/// and/or update any information it has cached (such as its Envelope).
			/// </summary>
		public:
			virtual void GeometryChanged();

			/// <summary> 
			/// Notifies this Geometry that its Coordinates have been changed by an external
			/// party. When GeometryChanged is called, this method will be called for
			/// this Geometry and its component Geometries.
			/// </summary>
			virtual void GeometryChangedAction();

			/// <summary>  
			/// Returns <c>true</c> if the DE-9IM intersection matrix for the two
			/// <c>Geometry</c>s is FF*FF****.
			/// </summary>
			/// <param name="g">The <c>Geometry</c> with which to compare this <c>Geometry</c>.</param>
			/// <returns><c>true</c> if the two <c>Geometry</c>s are disjoint.</returns>
			virtual bool Disjoint(Geometry ^g);

			/// <summary>  
			/// Returns <c>true</c> if the DE-9IM intersection matrix for the two
			/// <c>Geometry</c>s is FT*******, F**T***** or F***T****.
			/// </summary>
			/// <param name="g">The <c>Geometry</c> with which to compare this <c>Geometry</c>.</param>
			/// <returns>
			/// <c>true</c> if the two <c>Geometry</c>s touch;
			/// Returns false if both <c>Geometry</c>s are points.
			/// </returns>
			virtual bool Touches(Geometry ^g);

			/// <summary>  
			/// Returns <c>true</c> if <c>disjoint</c> returns false.
			/// </summary>
			/// <param name="g">The <c>Geometry</c> with which to compare this <c>Geometry</c>.</param>
			/// <returns><c>true</c> if the two <c>Geometry</c>s intersect.</returns>
			virtual bool Intersects(Geometry ^g);

			/// <summary>  
			/// Returns <c>true</c> if the DE-9IM intersection matrix for the two
			/// <c>Geometry</c>s is
			///  T*T****** (for a point and a curve, a point and an area or a line
			/// and an area) 0******** (for two curves).
			/// </summary>
			/// <param name="g">The <c>Geometry</c> with which to compare this <c>Geometry</c>.</param>
			/// <returns>
			/// <c>true</c> if the two <c>Geometry</c>s cross.
			/// For this function to return <c>true</c>, the <c>Geometry</c>
			/// s must be a point and a curve; a point and a surface; two curves; or a
			/// curve and a surface.
			/// </returns>
			virtual bool Crosses(Geometry ^g);

			/// <summary>
			/// Returns <c>true</c> if the DE-9IM intersection matrix for the two
			/// <c>Geometry</c>s is T*F**F***.
			/// </summary>
			/// <param name="g">The <c>Geometry</c> with which to compare this <c>Geometry</c>.</param>
			/// <returns><c>true</c> if this <c>Geometry</c> is within <c>other</c>.</returns>
			virtual bool Within(Geometry ^g);



			/// <summary>
			/// Returns <c>true</c> if the DE-9IM intersection matrix for the two
			/// <c>Geometry</c>s is
			///  T*T***T** (for two points or two surfaces)
			///  1*T***T** (for two curves).
			/// </summary>
			/// <param name="g">The <c>Geometry</c> with which to compare this <c>Geometry</c>.</param>
			/// <returns>
			/// <c>true</c> if the two <c>Geometry</c>s overlap.
			/// For this function to return <c>true</c>, the <c>Geometry</c>
			/// s must be two points, two curves or two surfaces.
			/// </returns>
			virtual bool Overlaps(Geometry ^g);

			/// <summary>
			/// Returns <c>true</c> if this geometry covers the specified geometry.
			/// <para>
			/// The <c>Covers</c> predicate has the following equivalent definitions:
			///     - Every point of the other geometry is a point of this geometry.
			///     - The DE-9IM Intersection Matrix for the two geometries is <c>T*****FF*</c> or <c>*T****FF*</c> or <c>***T**FF*</c> or <c>****T*FF*</c>.
			///     - <c>g.CoveredBy(this)</c> (<c>Covers</c> is the inverse of <c>CoveredBy</c>).
			/// </para>
			/// Notice the difference between <c>Covers</c> and <c>Contains</c>: <c>Covers</c> is a more inclusive relation.
			/// In particular, unlike <c>Contains</c> it does not distinguish between
			/// points in the boundary and in the interior of geometries.        
			/// </summary>
			/// <remarks>
			/// For most situations, <c>Covers</c> should be used in preference to <c>Contains</c>.
			/// As an added benefit, <c>Covers</c> is more amenable to optimization, and hence should be more performant.
			/// </remarks>
			/// <param name="g">The <c>Geometry</c> with which to compare this <c>Geometry</c></param>
			/// <returns><c>true</c> if this <c>Geometry</c> covers <paramref name="g" /></returns>
			/// <seealso cref="Geometry.Contains" />
			/// <seealso cref="Geometry.CoveredBy" />
			virtual bool Covers(Geometry ^g);

			/// <summary>
			/// Returns <c>true</c> if this geometry is covered by the specified geometry.
			/// <para>
			/// The <c>CoveredBy</c> predicate has the following equivalent definitions:
			///     - Every point of this geometry is a point of the other geometry.
			///     - The DE-9IM Intersection Matrix for the two geometries is <c>T*F**F***</c> or <c>*TF**F***</c> or <c>**FT*F***</c> or <c>**F*TF***</c>.
			///     - <c>g.Covers(this)</c> (<c>CoveredBy</c> is the inverse of <c>Covers</c>).
			/// </para>
			/// Notice the difference between <c>CoveredBy</c> and <c>Within</c>: <c>CoveredBy</c> is a more inclusive relation.
			/// </summary>
			/// <param name="g">The <c>Geometry</c> with which to compare this <c>Geometry</c></param>.
			/// <returns><c>true</c> if this <c>Geometry</c> is covered by <paramref name="g" />.</returns>
			/// <seealso cref="Geometry.Within" />
			/// <seealso cref="Geometry.Covers" />
			virtual bool CoveredBy(Geometry ^g);

			/// <summary>  
			/// Returns <c>true</c> if the elements in the DE-9IM intersection
			/// matrix for the two <c>Geometry</c>s match the elements in <c>intersectionPattern</c>
			/// , which may be:
			///  0
			///  1
			///  2
			///  T ( = 0, 1 or 2)
			///  F ( = -1)
			///  * ( = -1, 0, 1 or 2)
			/// For more information on the DE-9IM, see the OpenGIS Simple Features
			/// Specification.
			/// </summary>
			/// <param name="g">The <c>Geometry</c> with which to compare this <c>Geometry</c>.</param>
			/// <param name="intersectionPattern">The pattern against which to check the intersection matrix for the two <c>Geometry</c>s.</param>
			/// <returns><c>true</c> if the DE-9IM intersection matrix for the two <c>Geometry</c>s match <c>intersectionPattern</c>.</returns>
			virtual bool Relate(Geometry ^g, String ^intersectionPattern);

			/// <summary>
			/// Returns the DE-9IM intersection matrix for the two <c>Geometry</c>s.
			/// </summary>
			/// <param name="g">The <c>Geometry</c> with which to compare this <c>Geometry</c></param>
			/// <returns>
			/// A matrix describing the intersections of the interiors,
			/// boundaries and exteriors of the two <c>Geometry</c>s.
			/// </returns>
			virtual IIntersectionMatrix ^Relate(Geometry ^g);

			/// <summary>
			/// Returns <c>true</c> if the DE-9IM intersection matrix for the two
			/// <c>Geometry</c>s is T*F**FFF*.
			/// </summary>
			/// <param name="g">The <c>Geometry</c> with which to compare this <c>Geometry</c>.</param>
			/// <returns><c>true</c> if the two <c>Geometry</c>s are equal.</returns>
			virtual bool Equals(Geometry ^g);



			/// <summary>
			/// Returns the Well-known Text representation of this <c>Geometry</c>.
			/// For a definition of the Well-known Text format, see the OpenGIS Simple
			/// Features Specification.
			/// </summary>
			/// <returns>
			/// The Well-known Text representation of this <c>Geometry</c>.
			/// </returns>
			virtual String ^ToString() override;

			/// <summary>
			/// Returns the Well-known Text representation of this <c>Geometry</c>.
			/// For a definition of the Well-known Text format, see the OpenGIS Simple
			/// Features Specification.
			/// </summary>
			/// <returns>
			/// The Well-known Text representation of this <c>Geometry</c>.
			/// </returns>
			virtual String ^ToText();

			/// <summary>
			/// Returns the Well-known Binary representation of this <c>Geometry</c>.
			/// For a definition of the Well-known Binary format, see the OpenGIS Simple
			/// Features Specification.
			/// </summary>
			/// <returns>The Well-known Binary representation of this <c>Geometry</c>.</returns>
			virtual array<Byte> ^ToBinary();


			/// <summary>
			/// Returns the feature representation as GML 2.1.1 XML document.
			/// This XML document is based on <c>Geometry.xsd</c> schema.
			/// NO features or XLink are implemented here!
			/// </summary>        
			virtual XmlReader ^ToGMLFeature();

			/// <summary>
			/// Returns a GML string for this geometry
			/// </summary>
			/// <returns>A String with the GML</returns>
			virtual String ^ExportToGML() sealed;






			/// <summary>
			/// Returns the smallest convex <c>Polygon</c> that contains all the
			/// points in the <c>Geometry</c>. This obviously applies only to <c>Geometry</c>
			/// s which contain 3 or more points.
			/// </summary>
			/// <returns>the minimum-area convex polygon containing this <c>Geometry</c>'s points.</returns>
			virtual Geometry ^ConvexHull();

			/// <summary>
			/// Returns a <c>Geometry</c> representing the points shared by this
			/// <c>Geometry</c> and <c>other</c>.
			/// </summary>
			/// <param name="other">The <c>Geometry</c> with which to compute the intersection.</param>
			/// <returns>The points common to the two <c>Geometry</c>s.</returns>
			virtual Geometry ^Intersection(Geometry ^other);

			/// <summary>
			/// Forces the cached envelope to be re-calculated using the coordinates.
			/// </summary>
			virtual void UpdateEnvelope();

			/// <summary>
			/// Clears any cached envelopes
			/// </summary>
			virtual void ClearEnvelope();

			/// <summary>
			/// Returns a <c>Geometry</c> representing all the points in this <c>Geometry</c>
			/// and <c>other</c>.
			/// </summary>
			/// <param name="other">The <c>Geometry</c> with which to compute the union.</param>
			/// <returns>A set combining the points of this <c>Geometry</c> and the points of <c>other</c>.</returns>
			virtual Geometry ^Union(Geometry ^other);

			/// <summary>
			/// Returns a <c>Geometry</c> representing the points making up this
			/// <c>Geometry</c> that do not make up <c>other</c>. This method
			/// returns the closure of the resultant <c>Geometry</c>.
			/// </summary>
			/// <param name="other">The <c>Geometry</c> with which to compute the difference.</param>
			/// <returns>The point set difference of this <c>Geometry</c> with <c>other</c>.</returns>
			virtual Geometry ^Difference(Geometry ^other);

			/// <summary>
			/// Returns a set combining the points in this <c>Geometry</c> not in
			/// <c>other</c>, and the points in <c>other</c> not in this
			/// <c>Geometry</c>. This method returns the closure of the resultant
			/// <c>Geometry</c>.
			/// </summary>
			/// <param name="other">The <c>Geometry</c> with which to compute the symmetric difference.</param>
			/// <returns>The point set symmetric difference of this <c>Geometry</c> with <c>other</c>.</returns>
			virtual Geometry ^SymmetricDifference(Geometry ^other);

			/// <summary>
			/// Returns true if the two <c>Geometry</c>s are exactly equal,
			/// up to a specified tolerance.
			/// Two Geometries are exactly within a tolerance equal iff:
			/// they have the same class,
			/// they have the same values of Coordinates,
			/// within the given tolerance distance, in their internal
			/// Coordinate lists, in exactly the same order.
			/// If this and the other <c>Geometry</c>s are
			/// composites and any children are not <c>Geometry</c>s, returns
			/// false.
			/// </summary>
			/// <param name="other">The <c>Geometry</c> with which to compare this <c>Geometry</c></param>
			/// <param name="tolerance">Distance at or below which two Coordinates will be considered equal.</param>
			/// <returns>
			/// <c>true</c> if this and the other <c>Geometry</c>
			/// are of the same class and have equal internal data.
			/// </returns>
			virtual bool EqualsExact(Geometry ^other, double tolerance) abstract;

			/// <summary>
			/// Returns true if the two <c>Geometry</c>s are exactly equal.
			/// Two Geometries are exactly equal iff:
			/// they have the same class,
			/// they have the same values of Coordinates in their internal
			/// Coordinate lists, in exactly the same order.
			/// If this and the other <c>Geometry</c>s are
			/// composites and any children are not <c>Geometry</c>s, returns
			/// false.
			/// This provides a stricter test of equality than <c>equals</c>.
			/// </summary>
			/// <param name="other">The <c>Geometry</c> with which to compare this <c>Geometry</c>.</param>
			/// <returns>
			/// <c>true</c> if this and the other <c>Geometry</c>
			/// are of the same class and have equal internal data.
			/// </returns>
			virtual bool EqualsExact(Geometry ^other);

			/// <summary>
			/// Performs an operation with or on this <c>Geometry</c>'s
			/// coordinates. If you are using this method to modify the point, be sure
			/// to call GeometryChanged() afterwards. Notice that you cannot use this
			/// method to
			/// modify this Geometry if its underlying CoordinateSequence's Get method
			/// returns a copy of the Coordinate, rather than the actual Coordinate stored
			/// (if it even stores Coordinates at all).
			/// </summary>
			/// <param name="filter">The filter to apply to this <c>Geometry</c>'s coordinates</param>
			virtual void Apply(ICoordinateFilter ^filter) abstract;

			/// <summary>
			/// Performs an operation with or on this <c>Geometry</c> and its
			/// subelement <c>Geometry</c>s (if any).
			/// Only GeometryCollections and subclasses
			/// have subelement Geometry's.
			/// </summary>
			/// <param name="filter">
			/// The filter to apply to this <c>Geometry</c> (and
			/// its children, if it is a <c>GeometryCollection</c>).
			/// </param>
			virtual void Apply(GeometryFilter ^filter) abstract;

			/// <summary>
			/// Performs an operation with or on this Geometry and its
			/// component Geometry's. Only GeometryCollections and
			/// Polygons have component Geometry's; for Polygons they are the LinearRings
			/// of the shell and holes.
			/// </summary>
			/// <param name="filter">The filter to apply to this <c>Geometry</c>.</param>
			virtual void Apply(GeometryComponentFilter ^filter) abstract;

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
		//	virtual Object ^Clone() sealed = ICloneable::Clone;

			/// <summary>
			/// Allows each geometry to control any custom behavior that cannot be solved with MemberwiseClone.
			/// The Coordinates of the geometry are already duplicated.
			/// </summary>
			/// <param name="copy"></param>
		protected:
			virtual void OnCopy(Geometry ^copy);





			/// <summary>
			/// Converts this <c>Geometry</c> to normal form (or 
			/// canonical form ). Normal form is a unique representation for <c>Geometry</c>
			/// s. It can be used to test whether two <c>Geometry</c>s are equal
			/// in a way that is independent of the ordering of the coordinates within
			/// them. Normal form equality is a stronger condition than topological
			/// equality, but weaker than pointwise equality. The definitions for normal
			/// form use the standard lexicographical ordering for coordinates. "Sorted in
			/// order of coordinates" means the obvious extension of this ordering to
			/// sequences of coordinates.
			/// </summary>
		public:
			virtual void Normalize() abstract;

			/// <summary>
			/// Returns whether this <c>Geometry</c> is greater than, equal to,
			/// or less than another <c>Geometry</c>. 
			/// If their classes are different, they are compared using the following
			/// ordering:
			///     Point (lowest),
			///     MultiPoint,
			///     LineString,
			///     LinearRing,
			///     MultiLineString,
			///     Polygon,
			///     MultiPolygon,
			///     GeometryCollection (highest).
			/// If the two <c>Geometry</c>s have the same class, their first
			/// elements are compared. If those are the same, the second elements are
			/// compared, etc.
			/// </summary>
			/// <param name="o">A <c>Geometry</c> with which to compare this <c>Geometry</c></param>
			/// <returns>
			/// A positive number, 0, or a negative number, depending on whether
			/// this object is greater than, equal to, or less than <c>o</c>, as
			/// defined in "Normal Form For Geometry" in the NTS Technical
			/// Specifications.
			/// </returns>
			virtual int CompareTo(Object ^o);

			/// <summary>
			/// Returns whether the two <c>Geometry</c>s are equal, from the point
			/// of view of the <c>EqualsExact</c> method. Called by <c>EqualsExact</c>
			/// . In general, two <c>Geometry</c> classes are considered to be
			/// "equivalent" only if they are the same class. An exception is <c>LineString</c>
			/// , which is considered to be equivalent to its subclasses.
			/// </summary>
			/// <param name="other">The <c>Geometry</c> with which to compare this <c>Geometry</c> for equality.</param>
			/// <returns>
			/// <c>true</c> if the classes of the two <c>Geometry</c>
			/// s are considered to be equal by the <c>equalsExact</c> method.
			/// </returns>
		protected:
			virtual bool IsEquivalentClass(Geometry ^other);

			/// <summary>
			/// Throws an exception if <c>g</c>'s class is <c>GeometryCollection</c>. 
			/// (Its subclasses do not trigger an exception).
			/// </summary>
			/// <param name="g">
			/// The <c>Geometry</c> to check;
			/// throws  ArgumentException  if <c>g</c> is a <c>GeometryCollection</c>
			/// but not one of its subclasses.
			/// </param>        
			virtual void CheckNotGeometryCollection(Geometry ^g);

			/// <summary>
			/// Returns the minimum and maximum x and y values in this <c>Geometry</c>
			/// , or a null <c>Envelope</c> if this <c>Geometry</c> is empty.
			/// Unlike <c>EnvelopeInternal</c>, this method calculates the <c>Envelope</c>
			/// each time it is called; <c>EnvelopeInternal</c> caches the result
			/// of this method.        
			/// </summary>
			/// <returns>
			/// This <c>Geometry</c>s bounding box; if the <c>Geometry</c>
			/// is empty, <c>Envelope.IsNull</c> will return <c>true</c>.
			/// </returns>
			virtual Geometries::Envelope ^ComputeEnvelopeInternal() abstract;

			/// <summary>
			/// Returns whether this <c>Geometry</c> is greater than, equal to,
			/// or less than another <c>Geometry</c> having the same class.
			/// </summary>
			/// <param name="o">A <c>Geometry</c> having the same class as this <c>Geometry</c>.</param>
			/// <returns>
			/// A positive number, 0, or a negative number, depending on whether
			/// this object is greater than, equal to, or less than <c>o</c>, as
			/// defined in "Normal Form For Geometry" in the NTS Technical
			/// Specifications.
			/// </returns>
		public:
			virtual int CompareToSameClass(Object ^o) abstract;

			/// <summary>
			/// Returns the first non-zero result of <c>CompareTo</c> encountered as
			/// the two <c>Collection</c>s are iterated over. If, by the time one of
			/// the iterations is complete, no non-zero result has been encountered,
			/// returns 0 if the other iteration is also complete. If <c>b</c>
			/// completes before <c>a</c>, a positive number is returned; if a
			/// before b, a negative number.
			/// </summary>
			/// <param name="a">A <c>Collection</c> of <c>IComparable</c>s.</param>
			/// <param name="b">A <c>Collection</c> of <c>IComparable</c>s.</param>
			/// <returns>The first non-zero <c>compareTo</c> result, if any; otherwise, zero.</returns>
		protected:
			virtual int Compare(ArrayList ^a, ArrayList ^b);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="a"></param>
			/// <param name="b"></param>
			/// <param name="tolerance"></param>
			/// <returns></returns>
			virtual bool Equal(Geometries::Coordinate ^a, Geometries::Coordinate ^b, double tolerance);

			/// <summary>
			/// 
			/// </summary>
		private:
			property int ClassSortIndex
			{
				int get();
			}

			/// <summary>
			/// 
			/// </summary>
			/// <param name="coord"></param>
			/// <param name="exemplar"></param>
			/// <returns></returns>
			static Point ^CreatePointFromInternalCoord(Geometries::Coordinate ^coord, Geometry ^exemplar);

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
		public:
			property bool IsRectangle
			{
				virtual bool get();
			}

			/* BEGIN ADDED BY MPAUL42: monoGIS team */

			/// <summary>
			/// A predefined <see cref="GeometryFactory" /> with <see cref="PrecisionModel" /> <c> == </c> <see cref="PrecisionModels.Fixed" />.
			/// </summary>
			/// <seealso cref="GeometryFactory.Default" />
			/// <seealso cref="GeometryFactory.Fixed"/>
			static GeometryFactory ^DefaultFactory = gcnew GeometryFactory();

			/* END ADDED BY MPAUL42: monoGIS team */



			#pragma region Geometry Members


		private:
			Geometry ^boundary;

			/// <summary>  
			/// Returns the boundary, or the empty point if this <c>Geometry</c>
			/// is empty. For a discussion of this function, see the OpenGIS Simple
			/// Features Specification. As stated in SFS Section 2.1.13.1, "the boundary
			/// of a Geometry is a set of Geometries of the next lower dimension."
			/// </summary>
			/// <returns>The closure of the combinatorial boundary of this <c>Geometry</c>.</returns>
		public:
			property Geometry ^Boundary
			{
				virtual Geometry ^get();
				virtual void set(Geometry ^value);
			}

			/// <summary>
			/// Returns a buffer region around this <c>Geometry</c> having the given
			/// width and with a specified number of segments used to approximate curves.
			/// The buffer of a Geometry is the Minkowski sum of the Geometry with
			/// a disc of radius <c>distance</c>.  Curves in the buffer polygon are
			/// approximated with line segments.  This method allows specifying the
			/// accuracy of that approximation.
			/// </summary>
			/// <param name="distance">
			/// The width of the buffer, interpreted according to the
			/// <c>PrecisionModel</c> of the <c>Geometry</c>.
			/// </param>
			/// <param name="quadrantSegments">The number of segments to use to approximate a quadrant of a circle.</param>
			/// <param name="endCapStyle">Cap Style to use for compute buffer.</param>
			/// <returns>
			/// All points whose distance from this <c>Geometry</c>
			/// are less than or equal to <c>distance</c>.
			/// </returns>
			virtual Geometry ^Buffer(double distance, int quadrantSegments, BufferStyles endCapStyle);

			/// <summary>
			/// Returns a buffer region around this <c>Geometry</c> having the given
			/// width and with a specified number of segments used to approximate curves.
			/// The buffer of a Geometry is the Minkowski sum of the Geometry with
			/// a disc of radius <c>distance</c>.  Curves in the buffer polygon are
			/// approximated with line segments.  This method allows specifying the
			/// accuracy of that approximation.
			/// </summary>
			/// <param name="distance">
			/// The width of the buffer, interpreted according to the
			/// <c>PrecisionModel</c> of the <c>Geometry</c>.
			/// </param>
			/// <param name="quadrantSegments">The number of segments to use to approximate a quadrant of a circle.</param>
			/// <returns>
			/// All points whose distance from this <c>Geometry</c>
			/// are less than or equal to <c>distance</c>.
			/// </returns>
			virtual Geometry ^Buffer(double distance, int quadrantSegments);

			/// <summary>
			/// Returns a buffer region around this <c>Geometry</c> having the given width.
			/// The buffer of a Geometry is the Minkowski sum or difference of the Geometry with a disc of radius <c>distance</c>.
			/// </summary>
			/// <param name="distance">
			/// The width of the buffer, interpreted according to the
			/// <c>PrecisionModel</c> of the <c>Geometry</c>.
			/// </param>
			/// <param name="endCapStyle">Cap Style to use for compute buffer.</param>
			/// <returns>
			/// All points whose distance from this <c>Geometry</c>
			/// are less than or equal to <c>distance</c>.
			/// </returns>
			virtual Geometry ^Buffer(double distance, BufferStyles endCapStyle);

			/// <summary>
			/// Returns a buffer region around this <c>Geometry</c> having the given width.
			/// The buffer of a Geometry is the Minkowski sum or difference of the Geometry with a disc of radius <c>distance</c>.
			/// </summary>
			/// <param name="distance">
			/// The width of the buffer, interpreted according to the
			/// <c>PrecisionModel</c> of the <c>Geometry</c>.
			/// </param>
			/// <returns>
			/// All points whose distance from this <c>Geometry</c>
			/// are less than or equal to <c>distance</c>.
			/// </returns>
			virtual Geometry ^Buffer(double distance);

			/// <summary> 
			/// Computes the centroid of this <c>Geometry</c>.
			/// The centroid is equal to the centroid of the set of component Geometries of highest
			/// dimension (since the lower-dimension geometries contribute zero "weight" to the centroid).
			/// </summary>
			/// <returns>A Point which is the centroid of this Geometry.</returns>
			property Point ^Centroid
			{
				virtual Point ^get();

			}

			/// <summary>
			/// Returns <c>true</c> if <c>other.within(this)</c> returns <c>true</c>.
			/// </summary>
			/// <param name="geom">The <c>Geometry</c> with which to compare this <c>Geometry</c>.</param>
			/// <returns><c>true</c> if this <c>Geometry</c> contains <c>other</c>.</returns>
			virtual bool Contains(Geometry ^geom);
			#pragma endregion

			#pragma region IBasicGeometry Members


			/// <summary>
			/// Tests the specified IEnvelope for an intersection with this Geometry
			/// </summary>
			/// <param name="env">The IEnvelope to test</param>
			/// <returns>True if the envelope intersects this geometry</returns>
			bool Intersects(Geometries::Envelope ^env);

			/// <summary>
			/// Tests the specified location to see if it intersects with this geometry
			/// </summary>
			/// <param name="x">The double X coordinate to test</param>
			/// <param name="y">The double Y coordinate to test</param>
			/// <returns>Boolean, true if the specified coordinates intersect this geometry</returns>
			bool Intersects(double x, double y);

			/// <summary>
			/// This will be overridden by the specific feature type since this is abstract
			/// </summary>
			property FeatureTypes FeatureType
			{
				virtual FeatureTypes get();
			}

			#pragma endregion



		};
	}
}
