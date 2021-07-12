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
// The Initial Developer of this Original Code is Ted Dunsford. Created 10/5/2009 2:42:17 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;


namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// SizeRange
		/// </summary>
		public ref class FeatureSizeRange
		{
			#pragma region Private Variables

		private:
			double _start = 0;
			double _end = 0;
			IFeatureSymbolizer ^_symbolizer;
			bool _useSizeRange = false;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of SizeRange
			/// </summary>
		public:
			FeatureSizeRange();

			/// <summary>
			/// Gets or sets the Point Size Range
			/// </summary>
			/// <param name="symbolizer"></param>
			/// <param name="start"></param>
			/// <param name="end"></param>
			FeatureSizeRange(IFeatureSymbolizer ^symbolizer, double start, double end);

			#pragma endregion

			#pragma region Methods


			/// <summary>
			/// Given a size, this will return the native
			/// symbolizer that has been adjusted to the
			/// specified size.
			/// </summary>
			/// <param name="size">The size of the symbol</param>
			/// <param name="color">The color of the symbol</param>
			/// <returns></returns>
			IFeatureSymbolizer ^GetSymbolizer(double size, Color ^color);




			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// Gets or sets the symbolizer that controls everything except for size.
			/// </summary>
			property IFeatureSymbolizer ^Symbolizer
			{
				IFeatureSymbolizer ^get();
				void set(IFeatureSymbolizer ^value);
			}

			/// <summary>
			/// Minimum size
			/// </summary>
			property double Start
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// Maximum size
			/// </summary>
			property double End
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// Gets or sets a boolean indicating if the size range should be used.
			/// </summary>
			property bool UseSizeRange
			{
				bool get();
				void set(bool value);
			}

			#pragma endregion



		};
	}
}
