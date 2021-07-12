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
// The original content was ported from the C language from the 4.6 version of Proj4 libraries. 
// Frank Warmerdam has released the full content of that version under the MIT license which is
// recognized as being approximately equivalent to public domain.  The original work was done 
// mostly by Gerald Evenden.  The latest versions of the C libraries can be obtained here:
// http://trac.osgeo.org/proj/
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/13/2009 11:22:02 AM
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
		/// Mollweide also acts as the base for Wag4 and Wag5
		/// </summary>
		public ref class Mollweide : Transform
		{
			#pragma region Private Variables


		private:
			double _cX = 0;
			double _cY = 0;
			double _cP = 0;
			static constexpr int MaxIter = 10;
			static constexpr double LoopTOL = 1E-7;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Mollweide
			/// </summary>
		public:
			Mollweide();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// The forward transform from geodetic units to linear units
			/// </summary>
			/// <param name="lp">The array of lambda, phi coordinates</param>
			/// <param name="xy">The array of x, y coordinates</param>
		protected:
			virtual void OnForward(array<double> ^lp, array<double> ^xy) override;

			/// <summary>
			/// The inverse transform from linear units to geodetic units
			/// </summary>
			/// <param name="xy">The double values for the input x and y values stored in an array</param>
			/// <param name="lp">The double values for the output lambda and phi values stored in an array</param>
			virtual void OnInverse(array<double> ^xy, array<double> ^lp) override;

			/// <summary>
			/// Initializes the transform using the parameters from the specified coordinate system information
			/// </summary>
			/// <param name="projInfo">A ProjectionInfo class contains all the standard and custom parameters needed to initialize this transform</param>
			virtual void OnInit(ProjectionInfo ^projInfo) override;

			/// <summary>
			/// Finalizes the setup based on the provided P paraemter
			/// </summary>
			/// <param name="p"></param>
			void Setup(double p);

			/// <summary>
			/// Gets or sets the x coefficient
			/// </summary>
			property double Cx
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// Gets or sets the y coefficient value
			/// </summary>
			property double Cy
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// Gets or sets the P coefficient
			/// </summary>
			property double Cp
			{
				double get();
				void set(double value);
			}

			#pragma endregion





		};
	}
}
