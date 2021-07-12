#pragma once

#include "Feature.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class IFeature; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/24/2009 1:27:58 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;

namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// FeatureEvent
		/// </summary>
		public ref class FeatureEventArgs : EventArgs
		{
			#pragma region Private Variables
		private:
			IFeature ^_feature;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of FeatureEvent
			/// </summary>
		public:
			FeatureEventArgs(IFeature ^inFeature);

			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets the feature being referenced by this event.
			/// </summary>
			property IFeature ^Feature
			{
				IFeature ^get();
			protected:
				void set(IFeature ^value);
			}

			#pragma endregion



		};
	}
}
