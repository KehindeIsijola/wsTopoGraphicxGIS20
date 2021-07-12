#pragma once

#include "../Legend/Legend.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class ILegend; } }
namespace TopoGraphicxGIS { namespace Components { ref class IBasicMap; } }
namespace TopoGraphicxGIS { namespace Components { namespace PreviewMap { ref class IPreviewMap; } } }
namespace TopoGraphicxGIS { namespace Components { ref class mwStatusStrip; } }

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Text;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		/// <summary>
		/// This is a read-only style interface that gives a plugin developer access
		/// to the major components.
		/// </summary>
		public interface class IPluginManager
		{



			/// <summary>
			/// The Legend (if any) associated with the plugin manager
			/// </summary>
			property ILegend ^Legend{ILegend ^get();}

			/// <summary>
			/// The main map associated with the plugin manager
			/// </summary>
			property IBasicMap ^Map{IBasicMap ^get();}



			/// <summary>
			/// The Menu Strip (if any) associated with the plugin manager
			/// </summary>
			property MenuStrip ^MenuStrip{MenuStrip ^get();}

			/// <summary>
			/// Controls whether or not a Plugin menu will be added to the MapMenuStrip
			/// specified by this Plugin Manager
			/// </summary>
			property bool PluginMenuIsVisible{bool get();}

			/// <summary>
			/// The Preview Map (if any) associated with the plugin manager
			/// </summary>
			property PreviewMap::IPreviewMap ^PreviewMap{PreviewMap::IPreviewMap ^get();}

			/// <summary>
			/// The StatusBar (if any) associated with the plugin manager
			/// </summary>
			property mwStatusStrip ^StatusBar{mwStatusStrip ^get();}


			/// <summary>
			/// The ToolStrip (if any) associated with the plugin manager
			/// </summary>
			property ToolStripContainer ^ToolStripContainer{ToolStripContainer ^get();}





		};
	}
}
