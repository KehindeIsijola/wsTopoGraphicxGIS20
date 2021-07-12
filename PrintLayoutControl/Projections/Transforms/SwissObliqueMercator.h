#pragma once

#include "Transform.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Projections { ref class ProjectionInfo; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/17/2009 10:09:09 AM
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
		/// SwissObliqueMercator
		/// </summary>
		public ref class SwissObliqueMercator : Transform
		{
			#pragma region Private Variables

		private:
			double _k = 0;
			double _c = 0;
			double _hlfE = 0;
			double _kR = 0;
			double _cosp0 = 0;
			double _sinp0 = 0;

			static constexpr double EPS = 1E-10;
			static constexpr int Niter = 6;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of SwissObliqueMercator
			/// </summary>
		public:
			SwissObliqueMercator();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Initializes the transform using the parameters from the specified coordinate system information
			/// </summary>
			/// <param name="projInfo">A ProjectionInfo class contains all the standard and custom parameters needed to initialize this transform</param>
		protected:
			virtual void OnInit(ProjectionInfo ^projInfo) override;
			/// <summary>
			/// The forward transform from geodetic units to linear units
			/// </summary>
			/// <param name="lp">The array of lambda, phi coordinates</param>
			/// <param name="xy">The array of x, y coordinates</param>
			virtual void OnForward(array<double> ^lp, array<double> ^xy) override;
			/// <summary>
			/// The inverse transform from linear units to geodetic units
			/// </summary>
			/// <param name="xy">The double values for the input x and y values stored in an array</param>
			/// <param name="lp">The double values for the output lambda and phi values stored in an array</param>
			virtual void OnInverse(array<double> ^xy, array<double> ^lp) override;

			#pragma endregion





		};
	}
}
