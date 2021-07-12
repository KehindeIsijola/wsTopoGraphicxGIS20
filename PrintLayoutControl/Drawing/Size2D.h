#pragma once

#include "Descriptor.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/11/2009 10:52:13 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// Size2D
		/// </summary>
		[Serializable, TypeConverter(Size2DConverter::typeid)]
		public ref class Size2D : Descriptor
		{
			#pragma region Private Variables
			/// <summary>
			/// Gets or sets the width
			/// </summary>
		public:
			[Serialize("Width")]
			double Width = 0;

			/// <summary>
			/// Gets or sets the height
			/// </summary>
			[Serialize("Height")]
			double Height = 0;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Size2D
			/// </summary>
			Size2D();

			/// <summary>
			/// Creates a new instance of a Size2D
			/// </summary>
			/// <param name="width">The double width</param>
			/// <param name="height">The double height</param>
			Size2D(double width, double height);

			#pragma endregion

			#pragma region Methods




			/// <summary>
			/// Tests for equality against an object.
			/// </summary>
			/// <param name="obj"></param>
			/// <returns></returns>
			virtual bool Equals(Object ^obj) override;

			/// <summary>
			/// Tests for equality against another size.  
			/// </summary>
			/// <param name="size">the size to compare this size to</param>
			/// <returns>boolean, true if the height and width are the same in each case.</returns>
			bool Equals(Size2D ^size);









			/// <summary>
			/// Gets the string equivalent of this object
			/// </summary>
			/// <returns></returns>
			virtual String ^ToString() override;

			#pragma endregion


			/// <summary>
			/// Determines if the height and width are both equal
			/// </summary>
			/// <param name="a"></param>
			/// <param name="b"></param>
			/// <returns></returns>
			static bool operator == (Size2D ^a, Size2D ^b);

			/// <summary>
			/// Determiens if the height and width are not equal
			/// </summary>
			/// <param name="a"></param>
			/// <param name="b"></param>
			/// <returns></returns>
			static bool operator != (Size2D ^a, Size2D ^b);

			/// <summary>
			/// Returns the basic hash code for the object. 
			/// </summary>
			/// <returns></returns>
			virtual int GetHashCode() override;

		protected:
			#pragma region methods


			/// <summary>
			/// Generates random doubles for the size from 1 to 100 for both the width and height
			/// </summary>
			virtual void OnRandomize(Random ^generator) override;



			#pragma endregion

		};
	}
}
