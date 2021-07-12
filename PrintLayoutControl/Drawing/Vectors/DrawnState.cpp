using namespace System;

#include "DrawnState.h"
#include "IFeatureCategory.h"

namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		DrawnState::DrawnState()
		{
		}

		DrawnState::DrawnState(IFeatureCategory ^category, bool selected, int chunk, bool visible)
		{
			_category = category;
			_isSelected = selected;
			_isVisible = visible;
			_chunk = chunk;
		}

		IFeatureCategory ^DrawnState::SchemeCategory::get()
		{
			return _category;
		}

		void DrawnState::SchemeCategory::set(IFeatureCategory ^value)
		{
			_category = value;
		}

		bool DrawnState::IsSelected::get()
		{
			return _isSelected;
		}

		void DrawnState::IsSelected::set(bool value)
		{
			_isSelected = value;
		}

		bool DrawnState::IsVisible::get()
		{
			return _isVisible;
		}

		void DrawnState::IsVisible::set(bool value)
		{
			_isVisible = value;
		}

		int DrawnState::Chunk::get()
		{
			return _chunk;
		}

		void DrawnState::Chunk::set(int value)
		{
			_chunk = value;
		}

		int DrawnState::GetHashCode()
		{
			  return __super::GetHashCode();
		}

		bool DrawnState::Equals(Object ^obj)
		{
			IDrawnState ^ds = dynamic_cast<IDrawnState^>(obj);
			if (ds == nullptr)
			{
				return false;
			}
			if (ds->Chunk != Chunk)
			{
				return false;
			}
			if (ds->IsSelected != IsSelected)
			{
				return false;
			}
			if (ds->IsVisible != IsVisible)
			{
				return false;
			}
			if (ds->SchemeCategory != SchemeCategory)
			{
				return false;
			}
			return true;
		}

		bool DrawnState::operator == (DrawnState ^u, IDrawnState ^v)
		{
			if (u->Chunk != v->Chunk)
			{
				return false;
			}
			if (u->IsSelected != v->IsSelected)
			{
				return false;
			}
			if (u->IsVisible != v->IsVisible)
			{
				return false;
			}
			if (u->SchemeCategory != v->SchemeCategory)
			{
				return false;
			}
			return true;
		}

		bool DrawnState::operator != (DrawnState ^u, IDrawnState ^v)
		{
			if (u->Chunk != v->Chunk)
			{
				return false;
			}
			if (u->IsSelected != v->IsSelected)
			{
				return false;
			}
			if (u->IsVisible != v->IsVisible)
			{
				return false;
			}
			if (u->SchemeCategory != v->SchemeCategory)
			{
				return false;
			}
			return true;
		}
	}
}
