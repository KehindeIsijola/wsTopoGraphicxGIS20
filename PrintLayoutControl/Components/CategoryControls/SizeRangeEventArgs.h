#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class FeatureSizeRange; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 10/6/2009 3:21:44 PM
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
		/// PointSizeRangeEventArgs
		/// </summary>
		public ref class SizeRangeEventArgs : EventArgs
		{
			#pragma region Private Variables

		private:
			double _startSize = 0;
			double _endSize = 0;
			IFeatureSymbolizer ^_template;
			bool _useSizeRange = false;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of PointSizeRangeEventArgs
			/// </summary>
		public:
			SizeRangeEventArgs(double startSize, double endSize, IFeatureSymbolizer ^template_Renamed, bool useSizeRange);

			/// <summary>
			/// Creates a new instance of the PointSizeRangeEventArgs derived from a PointSizeRange
			/// </summary>
			/// <param name="range"></param>
			SizeRangeEventArgs(FeatureSizeRange ^range);

			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets the start size of the size range
			/// </summary>
			property double StartSize
			{
				double get();
			protected:
				void set(double value);
			}

			/// <summary>
			/// Gets the end size of the range
			/// </summary>
			property double EndSize
			{
				double get();
			protected:
				void set(double value);
			}

			/// <summary>
			/// Gets a boolean indicating whether the size range should be used
			/// </summary>
			property bool UseSizeRange
			{
				bool get();
			protected:
				void set(bool value);
			}

			/// <summary>
			/// Gets the symbolizer template that describes everything not covered by a range parameter
			/// </summary>
			property IFeatureSymbolizer ^Template
			{
				IFeatureSymbolizer ^get();
			protected:
				void set(IFeatureSymbolizer ^value);
			}

			#pragma endregion



		};
	}
}
