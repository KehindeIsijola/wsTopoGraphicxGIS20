#pragma once


#include "IEsriString.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Drawing/Descriptor.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/13/2009 2:54:46 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace TopoGraphicxGIS::Drawing;


namespace TopoGraphicxGIS
{
	namespace Projections
	{


		/// <summary>
		/// Unit
		/// </summary>
		public ref class AngularUnit : Descriptor, IEsriString
		{
			#pragma region Private Variables

		private:
			String ^_name;
			double _radians = 0;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Unit
			/// </summary>
		public:
			AngularUnit();

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the name of this 
			/// </summary>
			property String ^Name
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the constant to multiply against this unit to get radians.
			/// </summary>
			property double Radians
			{
				double get();
				void set(double value);

			}

			#pragma endregion




			#pragma region IEsriString Members


			/// <summary>
			/// Generates the Esri string from the values in this class
			/// </summary>
			/// <returns>The resulting esri string</returns>
			virtual String ^ToEsriString() sealed;

			/// <summary>
			/// Reads an esri string to determine the angular unit
			/// </summary>
			/// <param name="esriString">The esri string to read</param>
			virtual void ReadEsriString(String ^esriString) sealed;

			#pragma endregion
		};
	}
}
