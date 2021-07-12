#pragma once

using namespace System;

#include "FeatureLayerEventArgs.h"
#include "Selection.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ISelection; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureLayer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/18/2009 1:30:48 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// FeatureLayerSelectionEventArgs
		/// </summary>
		public ref class FeatureLayerSelectionEventArgs : FeatureLayerEventArgs
		{
			#pragma region Private Variables

		private:
			ISelection ^_selection;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of FeatureLayerSelectionEventArgs
			/// </summary>
		public:
			FeatureLayerSelectionEventArgs(IFeatureLayer ^fl, ISelection ^selection);

			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets the list of changed features
			/// </summary>
			property ISelection ^Selection
			{
				ISelection ^get();
			protected:
				void set(ISelection ^value);
			}




			#pragma endregion



		};
	}
}
