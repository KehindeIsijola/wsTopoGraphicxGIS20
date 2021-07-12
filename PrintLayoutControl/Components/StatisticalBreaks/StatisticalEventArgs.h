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
// The Initial Developer of this Original Code is Ted Dunsford. Created 9/27/2009 9:32:38 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace TopoGraphicxGIS::Drawing;


namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// StatisticalEventArgs
		/// </summary>
		public ref class StatisticalEventArgs : EventArgs
		{
			#pragma region Private Variables

		private:
			Statistics ^_stats;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of StatisticalEventArgs
			/// </summary>
		public:
			StatisticalEventArgs(Statistics ^statistics);

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the set of statistics related to this event.
			/// </summary>
			property Statistics ^Statistics
			{
				Statistics ^get();
			protected:
				void set(Statistics ^value);
			}


			#pragma endregion



		};
	}
}
