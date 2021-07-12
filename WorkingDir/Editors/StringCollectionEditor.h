#pragma once

#include <any>
#include <typeinfo>

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from MapWindow.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 10/8/2009 4:50:29 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace MapWindow;
using namespace MapWindow::Main;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Geometries;

namespace MapWindow
{
	namespace Forms
	{


		/// <summary>
		/// StringCollectionEditor
		/// </summary>
		class StringCollectionEditor : public CollectionEditor
		{
	//		#region Private Variables

	//		#endregion

	//		#region Constructors

			/// <summary>
			/// Creates a new instance of StringCollectionEditor
			/// </summary>
		public:
			StringCollectionEditor(std::type_info type);

	//		#endregion

	//		#region Methods

		protected:
			std::any CreateInstance(std::type_info itemType) override;


	//		#endregion

	//		#region Properties



	//		#endregion



		};
	}
}
