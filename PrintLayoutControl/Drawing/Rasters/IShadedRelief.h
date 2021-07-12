#pragma once

#include "../IDescriptor.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
//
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/27/2008 3:42:51 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// IShadedRelief
		/// </summary>
		public interface class IShadedRelief : IDescriptor
		{

			#pragma region Events

			/// <summary>
			/// Occurs when the shading for this object has been altered.
			/// </summary>
			event EventHandler ^ShadingChanged;

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Returns the normalized light direction in X, Y, Z format
			/// </summary>
			/// <returns></returns>
			FloatVector3 ^GetLightDirection();

			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// Gets or sets a float specifying how strong the ambient directional light is.  This should probably be about 1.
			/// </summary>
			property float AmbientIntensity{float get(); void set(float value);}

			/// <summary>
			/// This is kept separate from extrusion to reduce confusion.  This is a conversion factor that will
			/// convert the units of elevation into the same units that the latitude and longitude are stored in.
			/// To convert feet to decimal degrees is around a factor of .00000274
			/// </summary>
			property float ElevationFactor{float get(); void set(float value);}

			/// <summary>
			/// A float value expression that modifies the "height" of the apparent shaded relief.  A value
			/// of 1 should show the mountains at their true elevations, presuming the ElevationFactor is 
			/// correct.  A value of 0 would be totally flat, while 2 would be twice the value.
			/// </summary>
			property float Extrusion{float get(); void set(float value);}

			/// <summary>
			/// Gets or sets a boolean value indicating whether the ShadedRelief should be used or not.
			/// </summary>
			property bool IsUsed{bool get(); void set(bool value);}



			/// <summary>
			/// This specifies a float that should probably be around 1, which controls the light intensity.
			/// </summary>
			property float LightIntensity{float get(); void set(float value);}

			/// <summary>
			/// Gets the zenith angle in degrees measured with 0 at the horizon and 90 vertically up
			/// </summary>
			property double ZenithAngle{double get(); void set(double value);}

			/// <summary>
			/// The Azimuth light direction in degrees measured clockwise from North
			/// </summary>
			property double LightDirection{double get(); void set(double value);}

			/// <summary>
			/// Gets whether or not the values have been changed on this ShadedRelief more recently than
			/// a HillShade map has been calculated from it.
			/// </summary>
			property bool HasChanged{bool get(); void set(bool value);}






			#pragma endregion




		};
	}
}
