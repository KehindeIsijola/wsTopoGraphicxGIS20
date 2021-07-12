#include "MapPluginArgs.h"
#include "../Components/IMap.h"
#include "IMapPlugin.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		GeoPluginArgs::GeoPluginArgs()
		{

		}

		GeoPluginArgs::GeoPluginArgs(IMap ^map, ILegend ^legend, MenuStrip ^mainMenu, ToolStrip ^mainToolStrip, IProgressHandler ^progressHandler, List<IMapPlugin^> ^plugins, ToolStripContainer ^toolStripContainer)
		{
			_toolStripContainer = toolStripContainer;
			_map = map;
			_legend = legend;
			_mainMenu = mainMenu;
			_mainToolStrip = mainToolStrip;
			_plugins = plugins;
			_progressHandler = progressHandler;
		}

		IMap ^GeoPluginArgs::Map::get()
		{
			return _map;
		}

		ILegend ^GeoPluginArgs::Legend::get()
		{
			return _legend;
		}

		MenuStrip ^GeoPluginArgs::MainMenu::get()
		{
			return _mainMenu;
		}

		ToolStrip ^GeoPluginArgs::MainToolStrip::get()
		{
			return _mainToolStrip;
		}

		IProgressHandler ^GeoPluginArgs::ProgressHandler::get()
		{
			return _progressHandler;
		}

		List<IMapPlugin^> ^GeoPluginArgs::Plugins::get()
		{
			return _plugins;
		}

		ToolStripContainer ^GeoPluginArgs::ToolStripContainer::get()
		{
			return _toolStripContainer;
		}
	}
}
