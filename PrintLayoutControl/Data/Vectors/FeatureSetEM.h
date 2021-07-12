#pragma once

using namespace System;

#include "FieldJoinType.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/16/2009 2:15:12 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;
using namespace System::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// FeatureSetEM contains extension methods that should work for any IFeatureSet
		/// </summary>
		public ref class FeatureSetEM sealed abstract
		{

			/// <summary>
			/// Creates a new polygon featureset that is created by buffering each of the individual shapes.
			/// </summary>
			/// <param name="self">The IFeatureSet to buffer</param>
			/// <param name="distance">The double distance to buffer</param>
			/// <param name="copyAttributes">Boolean, if this is true, then the new featureset will have 
			/// the same attributes as the original.</param>
			/// <returns>The newly created IFeatureSet</returns>
		public:
			static IFeatureSet ^Buffer(IFeatureSet ^self, double distance, bool copyAttributes);


			/// <summary>
			/// Generates an empty featureset that has the combined fields from this featureset
			/// and the specified featureset.
			/// </summary>
			/// <param name="self">This featureset</param>
			/// <param name="other">The other featureset to combine fields with.</param>
			/// <returns></returns>
			static IFeatureSet ^CombinedFields(IFeatureSet ^self, IFeatureSet ^other);

			/// <summary>
			/// Calculates a union of any features that have a common value in the specified field.
			/// The output will only contain the specified field.  Example: Disolving a county 
			/// shapefile based on state name to produce a single polygon shaped like the state.
			/// </summary>
			/// <param name="self">The original featureSet to disolve the features of</param>
			/// <param name="fieldName">The string field name to use for the disolve operation</param>
			/// <returns>A featureset where the geometries of features with the same attribute in the specified field have been combined.</returns>
			static IFeatureSet ^Dissolve(IFeatureSet ^self, String ^fieldName);



			/// <summary>
			/// This tests each feature of the input  
			/// </summary>
			/// <param name="self">This featureSet</param>
			/// <param name="other">The featureSet to perform intersection with</param>
			/// <param name="joinType">The attribute join type</param>
			/// <param name="progHandler">A progress handler for status messages</param>
			/// <returns>An IFeatureSet with the intersecting features, broken down based on the join Type</returns>
			static IFeatureSet ^Intersection(IFeatureSet ^self, IFeatureSet ^other, FieldJoinType joinType, IProgressHandler ^progHandler);



		};
	}
}
