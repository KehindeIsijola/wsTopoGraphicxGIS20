#pragma once
#include "C:/TopoGraphicxGIS20/Projections/ProjectionInfo.h"
#include "SpaceTimeSupport.h"

using namespace System;


using namespace TopoGraphicxGIS::Projections;

namespace TopoGraphicxGIS
{
	namespace Data
	{
		/// <summary>
		/// A very generic interface that is implemented by any dataset, regardless of what kinds of data that it has.
		/// </summary>
		public interface class IDataSet
		{
			/// <summary>
			/// Gets or sets a string that describes as clearly as possible what type of
			/// elements are contained in this dataset.
			/// </summary>
			property String ^TypeName{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets or sets a string name identifying this dataset
			/// </summary>
			property String ^Name{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets or sets the proj-4 string for the projection for this dataset
			/// </summary>
			property ProjectionInfo ^Projection{ProjectionInfo ^get(); void set(ProjectionInfo ^value);}

			/// <summary>
			/// Gets or sets the space time support for this dataset.
			/// </summary>
			property TopoGraphicxGIS::Data::SpaceTimeSupport SpaceTimeSupport{TopoGraphicxGIS::Data::SpaceTimeSupport get(); 
			void set(TopoGraphicxGIS::Data::SpaceTimeSupport value);}

			/// <summary>
			/// This closes the data set.  Many times this will simply do nothing, but
			/// in some cases this may close an open connection to a datasource.
			/// </summary>
			void Close();




		};
	}
}
