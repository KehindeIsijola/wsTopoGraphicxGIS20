#pragma once

#include "../Components/Map.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Map { ref class IMap; } }
namespace TopoGraphicxGIS { namespace Map { ref class IMapPlugin; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/26/2009 5:50:21 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// IGeoPluginArgs
		/// </summary>
		public interface class IMapPluginArgs
		{

			#pragma region Properties

			/// <summary>
			/// Gets the Map associated with the plugin manager
			/// </summary>
			property IMap ^Map{IMap ^get();}

			/// <summary>
			/// Gets the Legend (Table of Contents) associated with the plugin manager
			/// </summary>
			property ILegend ^Legend{ILegend ^get();}

			/// <summary>
			/// Gets the Main Menu, if any, associated with the plugin manager
			/// </summary>
			property MenuStrip ^MainMenu{MenuStrip ^get();}

			/// <summary>
			/// Gets the ToolStrip if any associated with the plugin manager,
			/// if any.
			/// </summary>
			property ToolStrip ^MainToolStrip{ToolStrip ^get();}

			/// <summary>
			/// Gets the progress handler that is being used to display status messages.
			/// </summary>
			property IProgressHandler ^ProgressHandler{IProgressHandler ^get();}

			/// <summary>
			/// Gets the list of plugins
			/// </summary>
			property List<IMapPlugin^> ^Plugins{List<IMapPlugin^> ^get();}

			/// <summary>
			/// Gets the actual container for the tool strips
			/// </summary>
			property ToolStripContainer ^ToolStripContainer{ToolStripContainer ^get();}


			#pragma endregion



		};
	}
}
