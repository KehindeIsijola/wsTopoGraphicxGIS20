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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/27/2008 8:21:36 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// SizeD is just like a Size class except that it has double valued measures,
		/// and expresses sizes in three dimensions.
		/// </summary>
		[Serializable, TypeConverter(ExpandableObjectConverter::typeid)]
		public ref class SizeD : ISize
		{
			#pragma region Private Variables

		private:
			double _xSize = 0;
			double _ySize = 0;
			double _zSize = 0;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of SizeD
			/// </summary>
		public:
			SizeD();

			/// <summary>
			/// Creates a new SizeD structure.
			/// </summary>
			/// <param name="xSize">X or longitude size</param>
			/// <param name="ySize">Y or latitude size</param>
			/// <param name="zSize">Z or altitude size</param>
			SizeD(double xSize, double ySize, double zSize);

			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets or sets the size in the x direction or longitude
			/// </summary>
			property double XSize
			{
				virtual double get();
				virtual void set(double value);
			}

			/// <summary>
			/// Gets or sets the size in the y direction or latitude
			/// </summary>
			property double YSize
			{
				virtual double get();
				virtual void set(double value);
			}

			/// <summary>
			/// Gets or sets the size in the z direction or altitude
			/// </summary>
			property double ZSize
			{
				virtual double get();
				virtual void set(double value);
			}

			#pragma endregion



		};
	}
}
