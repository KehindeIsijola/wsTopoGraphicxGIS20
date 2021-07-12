#pragma once

using namespace System;

#include "../Scheme.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureCategory; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureScheme; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/20/2009 3:56:16 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// FeatureSchemeCategoryCollection
		/// </summary>
		public ref class FeatureCategoryCollection : ChangeEventList<IFeatureCategory^>
		{


		private:
			IFeatureScheme ^_scheme;

			/// <summary>
			/// Creates a new instance of the FeatureSchemeCategoryCollection
			/// </summary>
		public:
			FeatureCategoryCollection();

			/// <summary>
			/// Occurs when including legend items
			/// </summary>
			/// <param name="item"></param>
		protected:
			virtual void OnInclude(IFeatureCategory ^item) override;

			/// <summary>
			/// Occurs when excluding legend items
			/// </summary>
			/// <param name="item"></param>
			virtual void OnExclude(IFeatureCategory ^item) override;

			/// <summary>
			/// Optionally allows the scheme to identify itself for future reference.
			/// </summary>
		public:
			property IFeatureScheme ^Scheme
			{
				IFeatureScheme ^get();
				void set(IFeatureScheme ^value);
			}

		};
	}
}
