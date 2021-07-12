#pragma once

#include "../Descriptor.h"
#include "IShadedRelief.h"
#include "ElevationScenarios.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/17/2008 11:20:29 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing::Design;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// ShadedRelief
		/// </summary>
		public ref class ShadedRelief : Descriptor, IShadedRelief
		{

			#pragma region Events

			/// <summary>
			/// Occurs when the shading for this object has been altered.
			/// </summary>
		public:
			virtual event EventHandler ^ShadingChanged;

			#pragma endregion

			#pragma region Private Variables
		private:
			float _lightIntensity = 0;
			float _ambientIntensity = 0;
			float _extrusion = 0;
			float _elevationFactor = 0;
			bool _isUsed = false;
			bool _hasChanged = false; // set to true when a property changes, and false again when the raster symbolizer calculates the HillShadeMap
			double _lightDirection = 0;
			double _zenithAngle = 0;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of the ShadedRelief preset for elevation in feet and coordinates in decimal degrees
			/// </summary>
		public:
			ShadedRelief();

			/// <summary>
			/// Creates a new instance of ShadedRelief based on some more common
			/// elevation to goegraphic coordinate sysetem scenarios
			/// </summary>
			ShadedRelief(ElevationScenarios scenario);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Returns a normalized vector in 3 dimensions representing the angle
			/// of the light source.
			/// </summary>
			/// <returns></returns>
			virtual FloatVector3 ^GetLightDirection() sealed;







			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets a float specifying how strong the ambient directional light is.  This should probably be about 1.
			/// </summary>
			[Category("Shaded Relief"), Description("Gets or sets a float specifying how strong the ambient directional light is.  This should probably be about 1.")]
			property float AmbientIntensity
			{
				virtual float get() sealed;
				virtual void set(float value) sealed;
			}

			/// <summary>
			/// This is kept separate from extrusion to reduce confusion.  This is a conversion factor that will
			/// convert the units of elevation into the same units that the latitude and longitude are stored in.
			/// To convert feet to decimal degrees is around a factor of .00000274
			/// </summary>
			[Category("Shaded Relief"), Description("This is kept separate from extrusion to reduce confusion.  This is a conversion factor that will convert the units of elevation into the same units that the latitude and longitude are stored in.  To convert feet to decimal degrees is around a factor of .00000274")]
			property float ElevationFactor
			{
				virtual float get() sealed;
				virtual void set(float value) sealed;
			}

			/// <summary>
			/// A float value expression that modifies the "height" of the apparent shaded relief.  A value
			/// of 1 should show the mountains at their true elevations, presuming the ElevationFactor is 
			/// correct.  A value of 0 would be totally flat, while 2 would be twice the value.
			/// </summary>
			[Category("Shaded Relief"), Description("A float value expression that modifies the height of the apparent shaded relief.  A value of 1 should show the mountains at their true elevations, presuming the ElevationFactor is correct.  A value of 0 would be totally flat, while 2 would be twice the value.")]
			property float Extrusion
			{
				virtual float get() sealed;
				virtual void set(float value) sealed;
			}

			/// <summary>
			/// Gets or sets a boolean value indicating whether the ShadedRelief should be used or not.
			/// </summary>
			[Category("Shaded Relief"), Description("Gets or sets a boolean value indicating whether the ShadedRelief should be used or not.")]
			property bool IsUsed
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Gets or sets the zenith angle for the light direction in degrees from 0 (at the horizon) to 90 (straight up).
			/// </summary>
			[Category("Shaded Relief"), Editor(ZenithEditor::typeid, UITypeEditor::typeid), Description("Gets or sets the zenith angle for the light direction in degrees from 0 (at the horizon) to 90 (straight up).")]
			property double ZenithAngle
			{
				virtual double get() sealed;
				virtual void set(double value) sealed;
			}

			/// <summary>
			/// Gets or sets a double that represents the light direction in degrees clockwise from North
			/// </summary>
			[Category("Shaded Relief"), Editor(AzimuthAngleEditor::typeid, UITypeEditor::typeid), Description("The azimuth angle in degrees for the light direction.  The angle is measured clockwise from North.")]
			property double LightDirection
			{
				virtual double get() sealed;
				virtual void set(double value) sealed;
			}



			/// <summary>
			/// This specifies a float that should probably be around 1, which controls the light intensity.
			/// </summary>
			[Category("Shaded Relief"), Description("This specifies a float that should probably be around 1, which controls the light intensity.")]
			property float LightIntensity
			{
				virtual float get() sealed;
				virtual void set(float value) sealed;
			}

			/// <summary>
			/// Gets whether or not the values have been changed on this ShadedRelief more recently than
			/// a HillShade map has been calculated from it.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool HasChanged
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}






			#pragma endregion

			/// <summary>
			/// Fires the ShadingChanged event
			/// </summary>
		protected:
			virtual void OnShadingChanged();


		};
	}
}
