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
// The original content was ported from the C language from the 4.6 version of Proj4 libraries. 
// Frank Warmerdam has released the full content of that version under the MIT license which is
// recognized as being approximately equivalent to public domain.  The original work was done 
// mostly by Gerald Evenden.  The latest versions of the C libraries can be obtained here:
// http://trac.osgeo.org/proj/
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/17/2009 9:13:41 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;

namespace TopoGraphicxGIS
{
	namespace Projections
	{


		/// <summary>
		/// Gauss
		/// </summary>
		public ref class Gauss
		{
			#pragma region Private Variables

		private:
			initonly double _c;
			initonly double _k;
			initonly double _e;
			initonly double _ratexp;

			static constexpr int Phi = 0;
			static constexpr int Lambda = 1;
			static constexpr int MaxIter = 20;
			static constexpr double DelTOL = 1E-14;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Gauss
			/// </summary>
		public:
			Gauss(double e, double phi0, double %chi, double %rc);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Forward Gauss Transform from elp to slp
			/// </summary>
			/// <param name="elp"></param>
			/// <returns></returns>
			array<double> ^Forward(array<double> ^elp);

			/// <summary>
			/// Inverse gauss transform from slp to elp
			/// </summary>
			/// <param name="slp"></param>
			/// <returns></returns>
			array<double> ^Inverse(array<double> ^slp);


		private:
			static double Srat(double esinp, double exp);

			#pragma endregion

			#pragma region Properties



			#pragma endregion



		};
	}
}
