#pragma once

#include "IPluginManager.h"
#include "../Legend/Legend.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class IBasicMap; } }
namespace TopoGraphicxGIS { namespace Components { namespace PreviewMap { ref class IPreviewMap; } } }
namespace TopoGraphicxGIS { namespace Components { ref class ILegend; } }
namespace TopoGraphicxGIS { namespace Components { ref class mwStatusStrip; } }

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace System::Collections;
namespace TopoGraphicxGIS
{
	namespace Components
	{
		/// <summary>
		/// Event arguments for a plugin initialization
		/// </summary>
		public ref class PluginInitializeEventArgs : EventArgs, IPluginManager
		{
			#pragma region Private Variables

		private:
			IBasicMap ^_map;
			PreviewMap::IPreviewMap ^_previewMap;
			ILegend ^_legend;
			MenuStrip ^_menuStrip;
			mwStatusStrip ^_mwStatusStrip;
			bool _pluginMenuIsVisible = false;
			ToolStripContainer ^_toolStripContainer;

			#pragma endregion

			#pragma region Constructors



			#pragma endregion




			/// <summary>
			/// The Legend (if any) associated with the plugin manager
			/// </summary>
		public:
			property ILegend ^Legend
			{
				virtual ILegend ^get() sealed;
			protected:
				virtual void set(ILegend ^value) sealed;
			}

			/// <summary>
			/// The main map associated with this plugin manager
			/// </summary>
			property IBasicMap ^Map
			{
				virtual IBasicMap ^get() sealed;
			protected:
				virtual void set(IBasicMap ^value) sealed;
			}

			/// <summary>
			/// The Menu Strip (if any) associated with the plugin manager
			/// </summary>
			property MenuStrip ^MenuStrip
			{
				virtual MenuStrip ^get() sealed;
			protected:
				virtual void set(MenuStrip ^value) sealed;
			}

			/// <summary>
			/// The Preview Map (if any) associated with the plugin manager
			/// </summary>
			property PreviewMap::IPreviewMap ^PreviewMap
			{
				virtual PreviewMap::IPreviewMap ^get() sealed;
			protected:
				virtual void set(PreviewMap::IPreviewMap ^value) sealed;
			}

			/// <summary>
			/// Gets or sets whether or not the plugin Menu item is visible
			/// </summary>
			property bool PluginMenuIsVisible
			{
				virtual bool get() sealed;
			protected:
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// The StatusBar (if any) associated with the plugin manager
			/// </summary>
			property mwStatusStrip ^StatusBar
			{
				virtual mwStatusStrip ^get() sealed;
			protected:
				virtual void set(mwStatusStrip ^value) sealed;
			}


			/// <summary>
			/// The ToolStrip (if any) associated with the plugin manager
			/// </summary>
			property ToolStripContainer ^ToolStripContainer
			{
				virtual ToolStripContainer ^get() sealed;
			protected:
				virtual void set(ToolStripContainer ^value) sealed;
			}








		};
	}
}
