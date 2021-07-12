#pragma once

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/29/2008 11:01:44 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// SelectionEventArgs
		/// </summary>
		public ref class FeatureChangeArgs : EventArgs
		{
			#pragma region Private Variables


		private:
			List<int> ^_changedFeatures;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of SelectionEventArgs
			/// </summary>
		public:
			FeatureChangeArgs(List<int> ^inChangedFeatures);

			#pragma endregion



			#pragma region Properties

			/// <summary>
			/// Gets the list of features that were changed by this event.
			/// </summary>
			property List<int> ^ChangedFeatures
			{
				List<int> ^get();
			protected:
				void set(List<int> ^value);
			}


			#pragma endregion



		};
	}
}
