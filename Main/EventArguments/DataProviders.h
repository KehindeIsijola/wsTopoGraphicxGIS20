#pragma once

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/21/2008 4:50:33 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::PluginInterfaces;
namespace TopoGraphicxGIS
{
	namespace Main
	{


		/// <summary>
		/// DataProviders
		/// </summary>
		public ref class DataProviders : EventArgs
		{
			#pragma region Private Variables

		private:
			List<IDataProvider^> ^_providers;



			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DataProviders
			/// </summary>
			/// <param name="providers">Specifies a list of IDataProviders</param>
		public:
			DataProviders(List<IDataProvider^> ^providers);

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// Gets the list of providers for this event.
			/// </summary>
			property List<IDataProvider^> ^Providers
			{
				virtual List<IDataProvider^> ^get();
			protected:
				virtual void set(List<IDataProvider^> ^value);
			}

			#pragma endregion

			#pragma region Events

			#pragma endregion

			#pragma region Event Handlers

			#pragma endregion

			#pragma region Private Helper Functions

			#pragma endregion

		};
	}
}
