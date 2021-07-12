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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/31/2009 12:30:39 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::ComponentModel::Design;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// PointCategoryCollectionEditor
		/// </summary>
		public ref class PointCategoryCollectionEditor : CollectionEditor
		{
			#pragma region Private Variables

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of CharacterCollectionEditor
			/// </summary>
		public:
			PointCategoryCollectionEditor(Type ^inType);

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties



			#pragma endregion

			/// <summary>
			/// Overrides the default behavior so that we automatically can handle 
			/// creating new instances of interfaces.
			/// </summary>
			/// <param name="itemType"></param>
			/// <returns></returns>
		protected:
			virtual Object ^CreateInstance(Type ^itemType) override;

			/// <summary>
			/// This allows the item to be shown as a PointCategory, instead of just "Object"
			/// </summary>
			/// <returns></returns>
			virtual array<Type^> ^CreateNewItemTypes() override;




		};
	}
}
