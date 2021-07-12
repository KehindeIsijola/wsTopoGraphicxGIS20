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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/14/2009 2:31:49 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Drawing::Imaging;

namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// Smoother
		/// </summary>
		public ref class Smoother
		{

		private:
			value class ARGB
			{
			public:
				int A = 0;
				int R = 0;
				int G = 0;
				int B = 0;
				Byte ToByte(int val);
			};



			#pragma region Private Variables

		private:
			BitmapData ^_bmpData;
			array<Byte> ^_rgbData;
			ProgressMeter ^pm;
			array<Byte> ^_result;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Smoother
			/// </summary>
		public:
			Smoother(BitmapData ^inBmpData, array<Byte> ^inRgbData, IProgressHandler ^progHandler);



			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Calculates the smoothing by cycling through the values 
			/// </summary>
			/// <returns></returns>
			array<Byte> ^Smooth();


			#pragma endregion

			#pragma region Properties



			#pragma endregion

		private:
			void DoSmooth(int row, int col);

			ARGB GetColor(int row, int col);

			void PutColor(int row, int col, ARGB color);


		};
	}
}
