#pragma once

using namespace System;

#include "FieldJoinType.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class IFeature; } }
namespace TopoGraphicxGIS { namespace Data { ref class IFeatureSet; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/16/2009 12:11:19 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;
using namespace System::Data;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// Extension Methods for the Features
		/// </summary>
		public ref class FeatureEM sealed abstract
		{

			/// <summary>
			/// Calculates the area of the geometric portion of this feature.  This is 0 unless the feature
			/// is a polygon, or multi-polygon.
			/// </summary>
			/// <param name="self">The feature to test</param>
			/// <returns>The double valued area</returns>
		public:
			static double Area(IFeature ^self);

			/// <summary>
			/// Generates a new feature from the buffer of this feature.  The DataRow of 
			/// the new feature will be null.
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="distance">The double distance</param>
			/// <returns>An IFeature representing the output from the buffer operation</returns>
			static IFeature ^Buffer(IFeature ^self, double distance);

			/// <summary>
			/// Generates a buffer, but also adds the newly created feature to the specified output featureset.
			/// This will also compare the field names of the input featureset with the destination featureset.
			/// If a column name exists in both places, it will copy those values to the destination featureset.
			/// </summary>
			/// <param name="self">The feature to calcualate the buffer for.</param>
			/// <param name="distance">The double distance to use for calculating the buffer</param>
			/// <param name="destinationFeatureset">The output featureset to add this feature to and use
			/// as a reference for determining which data columns to copy.</param>
			/// <returns>The IFeature that represents the buffer feature.</returns>
			static IFeature ^Buffer(IFeature ^self, double distance, IFeatureSet ^destinationFeatureset);

			/// <summary>
			/// Returns a feature constructed from the centroid of this feature
			/// </summary>
			/// <param name="self">This feature</param>
			/// <returns>An IFeature that is also a point geometry</returns>
			static IFeature ^Centroid(IFeature ^self);





			/// <summary>
			/// Gets a boolean that is true if this feature contains the specified feature
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to test</param>
			/// <returns>Boolean, true if this feature contains the other feature</returns>
			static bool Contains(IFeature ^self, IFeature ^other);

			/// <summary>
			/// Gets a boolean that is true if this feature contains the specified feature
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to test</param>
			/// <returns>Boolean, true if this feature contains the other feature</returns>
			static bool Contains(IFeature ^self, IGeometry ^other);

			/// <summary>
			/// Calculates a new feature that has a geometry that is the convex hull of this feature.
			/// </summary>
			/// <param name="self">This feature</param>
			/// <returns>A new feature that is the convex hull of this feature.</returns>
			static IFeature ^ConvexHull(IFeature ^self);

			/// <summary>
			/// Calculates a new feature that has a geometry that is the convex hull of this feature.
			/// This also copies the attributes that are shared between this featureset and the
			/// specified destination featureset, and adds this feature to the destination featureset.
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="destinationFeatureset">The destination featureset to add this feature to</param>
			/// <returns>The newly created IFeature</returns>
			static IFeature ^ConvexHull(IFeature ^self, IFeatureSet ^destinationFeatureset);

			/// <summary>
			/// Gets a boolean that is true if the geometry of this feature is covered by the geometry
			/// of the specified feature
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The feature to compare this feature to</param>
			/// <returns>Boolean, true if this feature is covered by the specified feature</returns>
			static bool CoveredBy(IFeature ^self, IFeature ^other);

			/// <summary>
			/// Gets a boolean that is true if the geometry of this feature is covered by the geometry
			/// of the specified feature
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The feature to compare this feature to</param>
			/// <returns>Boolean, true if this feature is covered by the specified feature</returns>
			static bool CoveredBy(IFeature ^self, IGeometry ^other);


			/// <summary>
			/// Gets a boolean that is true if the geometry of this feature covers the geometry
			/// of the specified feature
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The feature to compare this feature to</param>
			/// <returns>Boolean, true if this feature covers the specified feature</returns>
			static bool Covers(IFeature ^self, IFeature ^other);

			/// <summary>
			/// Gets a boolean that is true if the geometry of this feature covers the geometry
			/// of the specified feature
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The feature to compare this feature to</param>
			/// <returns>Boolean, true if this feature covers the specified feature</returns>
			static bool Covers(IFeature ^self, IGeometry ^other);

			/// <summary>
			/// Gets a boolean that is true if the geometry of this feature crosses the geometry
			/// of the specified feature
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The feature to compare this feature to</param>
			/// <returns>Boolean, true if this feature crosses the specified feature</returns>
			static bool Crosses(IFeature ^self, IFeature ^other);

			/// <summary>
			/// Gets a boolean that is true if the geometry of this feature crosses the geometry
			/// of the specified feature
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The feature to compare this feature to</param>
			/// <returns>Boolean, true if this feature crosses the specified feature</returns>
			static bool Crosses(IFeature ^self, IGeometry ^other);

			/// <summary>
			/// Creates a new Feature that has a geometry that is the difference between this feature and the specified feature.
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to compare to.</param>
			/// <returns>A new feature that is the geometric difference between this feature and the specified feature.</returns>
			static IFeature ^Difference(IFeature ^self, IFeature ^other);

			/// <summary>
			/// Creates a new Feature that has a geometry that is the difference between this feature and the specified feature.
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to compare to.</param>
			/// <returns>A new feature that is the geometric difference between this feature and the specified feature.</returns>
			static IFeature ^Difference(IFeature ^self, IGeometry ^other);

			/// <summary>
			/// Creates a new Feature that has a geometry that is the difference between this feature and the specified feature.
			/// This also copies the attributes that are shared between this featureset and the
			/// specified destination featureset, and adds this feature to the destination featureset.
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to compare to.</param>
			/// <param name="destinationFeatureSet">The featureset to add the new feature to.</param>
			/// <param name="joinType">This clarifies the overall join strategy being used with regards to attribute fields.</param>
			/// <returns>A new feature that is the geometric difference between this feature and the specified feature.</returns>
			static IFeature ^Difference(IFeature ^self, IFeature ^other, IFeatureSet ^destinationFeatureSet, FieldJoinType joinType);

			// This handles the slightly complex business of attribute outputs.
		private:
			static void UpdateFields(IFeature ^self, IFeature ^other, IFeature ^result, IFeatureSet ^destinationFeatureSet, FieldJoinType joinType);

			/// <summary>
			/// Gets a boolean that is true if the geometry of this feature is disjoint with the geometry
			/// of the specified feature
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The feature to compare this feature to</param>
			/// <returns>Boolean, true if this feature is disjoint with the specified feature</returns>
		public:
			static bool Disjoint(IFeature ^self, IFeature ^other);

			/// <summary>
			/// Gets a boolean that is true if the geometry of this feature is disjoint with the geometry
			/// of the specified feature
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The feature to compare this feature to</param>
			/// <returns>Boolean, true if this feature is disjoint with the specified feature</returns>
			static bool Disjoint(IFeature ^self, IGeometry ^other);

			/// <summary>
			/// Gets a boolean that is true if the geometry of this feature is disjoint with the geometry
			/// of the specified feature
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The feature to compare this feature to</param>
			/// <returns>Boolean, true if this feature is disjoint with the specified feature</returns>
			static double Distance(IFeature ^self, IFeature ^other);

			/// <summary>
			/// Gets a boolean that is true if the geometry of this feature is disjoint with the geometry
			/// of the specified feature
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The feature to compare this feature to</param>
			/// <returns>Boolean, true if this feature is disjoint with the specified feature</returns>
			static double Distance(IFeature ^self, IGeometry ^other);


			/// <summary>
			/// Creates a new Feature that has a geometry that is the intersection between this feature and the specified feature.
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to compare to.</param>
			/// <returns>A new feature that is the geometric intersection between this feature and the specified feature.</returns>
			static IFeature ^Intersection(IFeature ^self, IFeature ^other);

			/// <summary>
			/// Creates a new Feature that has a geometry that is the intersection between this feature and the specified feature.
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to compare to.</param>
			/// <returns>A new feature that is the geometric intersection between this feature and the specified feature.</returns>
			static IFeature ^Intersection(IFeature ^self, IGeometry ^other);

			/// <summary>
			/// Creates a new Feature that has a geometry that is the intersection between this feature and the specified feature.
			/// This also copies the attributes that are shared between this featureset and the
			/// specified destination featureset, and adds this feature to the destination featureset.
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to compare to.</param>
			/// <param name="destinationFeatureSet">The featureset to add the new feature to.</param>
			/// <param name="joinType">This clarifies the overall join strategy being used with regards to attribute fields.</param>
			/// <returns>A new feature that is the geometric intersection between this feature and the specified feature.</returns>
			static IFeature ^Intersection(IFeature ^self, IFeature ^other, IFeatureSet ^destinationFeatureSet, FieldJoinType joinType);

			/// <summary>
			/// Gets a boolean that is true if this feature intersects the other feature.
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to test</param>
			/// <returns>Boolean, true if the two IFeatures intersect</returns>
			static bool Intersects(IFeature ^self, IFeature ^other);

			/// <summary>
			/// Gets a boolean that is true if this feature intersects the other feature.
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to test</param>
			/// <returns>Boolean, true if the two IFeatures intersect</returns>
			static bool Intersects(IFeature ^self, IGeometry ^other);

			/// <summary>
			/// This tests the current feature to see if the geometry intersects with the specified
			/// coordinate.
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="coordinate">The coordinate</param>
			/// <returns>Boolean if the coordinate intersects with this feature</returns>
			static bool Intersects(IFeature ^self, Coordinate ^coordinate);

			/// <summary>
			/// Gets a boolean that is true if this feature is within the specified distance of the other feature.
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to test</param>
			/// <param name="distance">The double distance criteria</param>
			/// <returns>Boolean, true if the other feature is within the specified distance of this feature</returns>
			static bool IsWithinDistance(IFeature ^self, IFeature ^other, double distance);

			/// <summary>
			/// Gets a boolean that is true if this feature is within the specified distance of the other feature.
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to test</param>
			/// <param name="distance">The double distance criteria</param>
			/// <returns>Boolean, true if the other feature is within the specified distance of this feature</returns>
			static bool IsWithinDistance(IFeature ^self, IGeometry ^other, double distance);

			/// <summary>
			/// Gets a boolean that is true if this feature overlaps the specified feature
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to test</param>
			/// <returns>Boolean, true if the two IFeatures overlap</returns>
			static bool Overlaps(IFeature ^self, IFeature ^other);

			/// <summary>
			/// Gets a boolean that is true if this feature overlaps the specified feature
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to test</param>
			/// <returns>Boolean, true if the two IFeatures overlap</returns>
			static bool Overlaps(IFeature ^self, IGeometry ^other);

			/// <summary>
			/// Gets a boolean that is true if the relationship between this feature and the other feature
			/// matches the relationship matrix specified by other
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to test</param>
			/// <param name="intersectionPattern">The string relationship pattern to test</param>
			/// <returns>Boolean, true if the other feature's relationship to this feature matches the relate expression.</returns>
			static bool Relates(IFeature ^self, IFeature ^other, String ^intersectionPattern);

			/// <summary>
			/// Gets a boolean that is true if the relationship between this feature and the other feature
			/// matches the relationship matrix specified by other
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to test</param>
			/// <param name="intersectionPattern">The string relationship pattern to test</param>
			/// <returns>Boolean, true if the other feature's relationship to this feature matches the relate expression.</returns>
			static bool Relates(IFeature ^self, IGeometry ^other, String ^intersectionPattern);


			/// <summary>
			/// Creates a new Feature that has a geometry that is the symmetric difference between this feature and the specified feature.
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to compare to.</param>
			/// <returns>A new feature that is the geometric symmetric difference between this feature and the specified feature.</returns>
			static IFeature ^SymmetricDifference(IFeature ^self, IFeature ^other);

			/// <summary>
			/// Creates a new Feature that has a geometry that is the symmetric difference between this feature and the specified feature.
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to compare to.</param>
			/// <returns>A new feature that is the geometric symmetric difference between this feature and the specified feature.</returns>
			static IFeature ^SymmetricDifference(IFeature ^self, IGeometry ^other);

			/// <summary>
			/// Creates a new Feature that has a geometry that is the symmetric difference between this feature and the specified feature.
			/// This also copies the attributes that are shared between this featureset and the
			/// specified destination featureset, and adds this feature to the destination featureset.
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to compare to.</param>
			/// <param name="destinationFeatureSet">The featureset to add the new feature to.</param>
			/// <param name="joinType">This clarifies the overall join strategy being used with regards to attribute fields.</param>
			/// <returns>A new feature that is the geometric symmetric difference between this feature and the specified feature.</returns>
			static IFeature ^SymmetricDifference(IFeature ^self, IFeature ^other, IFeatureSet ^destinationFeatureSet, FieldJoinType joinType);


			/// <summary>
			/// Gets a boolean that is true if this feature touches the specified feature
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to test</param>
			/// <returns>Boolean, true if the two IFeatures touch</returns>
			static bool Touches(IFeature ^self, IFeature ^other);

			/// <summary>
			/// Gets a boolean that is true if this feature touches the specified feature
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to test</param>
			/// <returns>Boolean, true if the two IFeatures touch</returns>
			static bool Touches(IFeature ^self, IGeometry ^other);


			/// <summary>
			/// Creates a new Feature that has a geometry that is the union between this feature and the specified feature.
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to compare to.</param>
			/// <returns>A new feature that is the geometric union between this feature and the specified feature.</returns>
			static IFeature ^Union(IFeature ^self, IFeature ^other);

			/// <summary>
			/// Creates a new Feature that has a geometry that is the union between this feature and the specified feature.
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to compare to.</param>
			/// <returns>A new feature that is the geometric union between this feature and the specified feature.</returns>
			static IFeature ^Union(IFeature ^self, IGeometry ^other);

			/// <summary>
			/// Creates a new Feature that has a geometry that is the symmetric difference between this feature and the specified feature.
			/// This also copies the attributes that are shared between this featureset and the
			/// specified destination featureset, and adds this feature to the destination featureset.
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to compare to.</param>
			/// <param name="destinationFeatureSet">The featureset to add the new feature to.</param>
			/// <param name="joinType">Clarifies how the attributes should be handled during the union</param>
			/// <returns>A new feature that is the geometric symmetric difference between this feature and the specified feature.</returns>
			static IFeature ^Union(IFeature ^self, IFeature ^other, IFeatureSet ^destinationFeatureSet, FieldJoinType joinType);



			/// <summary>
			/// Gets a boolean that is true if this feature is within the specified feature
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to test</param>
			/// <returns>Boolean, true if this feature is within the specified feature</returns>
			static bool Within(IFeature ^self, IFeature ^other);

			/// <summary>
			/// Gets a boolean that is true if this feature is within the specified feature
			/// </summary>
			/// <param name="self">This feature</param>
			/// <param name="other">The other feature to test</param>
			/// <returns>Boolean, true if this feature is within the specified feature</returns>
			static bool Within(IFeature ^self, IGeometry ^other);






		};
	}
}
