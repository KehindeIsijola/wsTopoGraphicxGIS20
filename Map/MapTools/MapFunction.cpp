#include "MapFunction.h"
#include "GeoMouseArgs.h"
#include "../Components/IMap.h"
#include "../Drawing/MapDrawArgs.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		MapFunction::MapFunction()
		{
			_enabled = false;
		}

		MapFunction::MapFunction(Map ^inMap)
		{
			Init(inMap);
		}

		void MapFunction::Cancel()
		{

		}

		void MapFunction::Draw(MapDrawArgs ^args)
		{
			//if (OnBeforeDrawing(args) == true) return; // handled
			OnDraw(args);
		}

		void MapFunction::Init(IMap ^inMap)
		{
			_map = inMap;
			_enabled = true;
		}

		String ^MapFunction::GetAvailableName(String ^baseName)
		{
			String ^newName = baseName;
			int i = 1;
			if (_map != nullptr)
			{
				if (_map->MapTools != nullptr)
				{
					while (_map->MapTools->ContainsKey(newName))
					{
						newName = newName + i;
						i++;
					}
				}
			}
			return newName;
		}

		void MapFunction::OnDraw(MapDrawArgs ^e)
		{

		}

		void MapFunction::DoMouseDoubleClick(GeoMouseArgs ^e)
		{
			OnMouseDoubleClick(e);
		}

		void MapFunction::OnMouseDoubleClick(GeoMouseArgs ^e)
		{
			if (MouseDoubleClick == nullptr)
			{
				return;
			}
			MouseDoubleClick(this, e);
		}

		void MapFunction::DoKeyUp(KeyEventArgs ^e)
		{
			OnKeyUp(e);
		}

		void MapFunction::OnKeyUp(KeyEventArgs ^e)
		{
			if (KeyUp == nullptr)
			{
				return;
			}
			KeyUp(this, e);
		}

		void MapFunction::DoMouseDown(GeoMouseArgs ^e)
		{
			OnMouseDown(e);
		}

		void MapFunction::OnMouseDown(GeoMouseArgs ^e)
		{
			if (MouseDown == nullptr)
			{
				return;
			}
			MouseDown(this, e);
		}

		void MapFunction::DoMouseUp(GeoMouseArgs ^e)
		{
			OnMouseUp(e);
		}

		void MapFunction::OnMouseUp(GeoMouseArgs ^e)
		{
			if (MouseUp == nullptr)
			{
				return;
			}
			MouseUp(this, e);

		}

		void MapFunction::DoMouseMove(GeoMouseArgs ^e)
		{
			OnMouseMove(e);
		}

		void MapFunction::OnMouseMove(GeoMouseArgs ^e)
		{
			if (MouseMove == nullptr)
			{
				return;
			}
			MouseMove(this, e);
		}

		void MapFunction::DoMouseWheel(GeoMouseArgs ^e)
		{
			OnMouseWheel(e);
		}

		void MapFunction::OnMouseWheel(GeoMouseArgs ^e)
		{
			if (MouseWheel == nullptr)
			{
				return;
			}
			MouseWheel(this, e);
		}

		Image ^MapFunction::ButtonImage::get()
		{
			return _buttonImage;
		}

		void MapFunction::ButtonImage::set(Image ^value)
		{
			_buttonImage = value;
		}

		Bitmap ^MapFunction::CursorBitmap::get()
		{
			return _cursorBitmap;
		}

		void MapFunction::CursorBitmap::set(Bitmap ^value)
		{
			_cursorBitmap = value;
		}

		bool MapFunction::Enabled::get()
		{
			return _enabled;
		}

		void MapFunction::Enabled::set(bool value)
		{
			_enabled = value;
		}

		IMap ^MapFunction::Map::get()
		{
			return _map;
		}

		void MapFunction::Map::set(IMap ^value)
		{
			_map = value;
		}

		String ^MapFunction::Name::get()
		{
			return _name;
		}

		void MapFunction::Name::set(String ^value)
		{
			_name = GetAvailableName(value);
		}

		bool MapFunction::PreventBackBuffer::get()
		{
			return _preventBackBuffer;
		}

		void MapFunction::PreventBackBuffer::set(bool value)
		{
			_preventBackBuffer = value;
		}

		void MapFunction::Activate()
		{
			OnActivate();
		}

		void MapFunction::Deactivate()
		{
			OnDeactivate();
		}

		void MapFunction::Unload()
		{
			OnUnload();
		}

		void MapFunction::OnUnload()
		{

		}

		void MapFunction::OnActivate()
		{
			_enabled = true;
		}

		void MapFunction::OnDeactivate()
		{
			_enabled = false;
		}
	}
}
