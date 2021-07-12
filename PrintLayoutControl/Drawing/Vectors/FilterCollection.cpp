using namespace System;

#include "FilterCollection.h"
#include "IDrawingFilter.h"
#include "IFeatureCategory.h"
#include "IDrawnState.h"
#include "DrawnState.h"

using namespace System::Collections::Generic;
using namespace System::Diagnostics;
using namespace System::Linq;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		FilterCollection::FilterCollection(IDrawingFilter ^inFilter, FilterTypes activeType)
		{
			_filter = inFilter;
			_activeType = activeType;
			Configure();
		}

		FilterCollection::FilterCollection(IDrawingFilter ^inFilter, FilterTypes activeType, bool isReadOnly)
		{
			_filter = inFilter;
			_activeType = activeType;
			_isReadOnly = isReadOnly;
			Configure();
		}

		void FilterCollection::Configure()
		{
			// Cache the active state of the filter.
			_selected = _filter->Selected;
			_visible = _filter->Visible;
			_chunk = _filter->Chunk;
			_category = _filter->Category;
			_useSelection = _filter->UseSelection;
			_useChunks = _filter->UseChunks;
			_useVisibility = _filter->UseVisibility;
			_useCategory = _filter->UseCategory;
		}

		void FilterCollection::Add(IFeature ^item)
		{
			if (_isReadOnly)
			{
				throw gcnew ReadOnlyException();
			}
			IDrawnState ^previousState = _filter[item];
			IFeatureCategory ^cat = previousState->SchemeCategory;
			if (_useCategory)
			{
				cat = _category;
			}
			bool sel = previousState->IsSelected;
			if (_useSelection)
			{
				sel = _selected;
			}
			int chunk = previousState->Chunk;
			if (_useChunks)
			{
				chunk = _chunk;
			}
			bool vis = previousState->IsVisible;
			if (_useVisibility)
			{
				vis = _visible;
			}

			_filter[item] = gcnew DrawnState(cat, sel, chunk, vis);
			OnChanged();
		}

		bool FilterCollection::AddRegion(IEnvelope ^region, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea)
		{
			bool added = false;
			SuspendChanges();
			affectedArea = gcnew Envelope();
			Stopwatch ^sw = gcnew Stopwatch();
			Stopwatch ^total = gcnew Stopwatch();
			total->Start();
			for each (IFeature ^f in FeatureList)
			{
				bool doAdd = false;
				if (_selectionMode == SelectionModes::IntersectsExtent)
				{
					if (region->Intersects(f->Envelope))
					{
						Add(f);
						affectedArea->ExpandToInclude(f->Envelope);
						added = true;
					}
				}
				else if (_selectionMode == SelectionModes::ContainsExtent)
				{
					if (region->Contains(f->Envelope))
					{
						Add(f);
						affectedArea->ExpandToInclude(f->Envelope);
						added = true;
					}
				}

				IGeometry ^reg;
				if (region->Width == 0 && region->Height == 0)
				{
					reg = gcnew Point(region->X, region->Y);
				}
				else if (region->Height == 0 || region->Width == 0)
				{
					array<Coordinate^> ^coords = gcnew array<Coordinate^>(2);
					coords[0] = gcnew Coordinate(region->X, region->Y);
					coords[1] = gcnew Coordinate(region->Bottom(), region->Right());
					reg = gcnew LineString(coords);
				}
				else
				{
					reg = region->ToPolygon();
				}
				IGeometry ^geom = Geometry::FromBasicGeometry(f->BasicGeometry);
				switch (_selectionMode)
				{
					case SelectionModes::Contains:
						if (region->Contains(f->Envelope))
						{

							doAdd = true;
						}
						else if (region->Intersects(f->Envelope))
						{

							if (reg->Contains(geom))
							{
								doAdd = true;
							}

						}
						break;
					case SelectionModes::CoveredBy:
						if (reg->CoveredBy(geom))
						{
							doAdd = true;
						}
						break;
					case SelectionModes::Covers:
						if (reg->Covers(geom))
						{
							doAdd = true;
						}
						break;
					case SelectionModes::Disjoint:
						if (reg->Disjoint(geom))
						{
							doAdd = true;
						}
						break;
					case SelectionModes::Intersects:

						if (region->Contains(f->Envelope))
						{
							doAdd = true;
						}
						else if (region->Intersects(f->Envelope))
						{
							if (reg->Intersects(geom))
							{
								doAdd = true;
							}
						}

						break;
					case SelectionModes::Overlaps:
						if (reg->Overlaps(geom))
						{
							doAdd = true;
						}
						break;
					case SelectionModes::Touches:
						if (reg->Touches(geom))
						{
							doAdd = true;
						}
						break;
					case SelectionModes::Within:
						if (reg->Within(geom))
						{
							doAdd = true;
						}
						break;
				}

				if (doAdd)
				{
					Add(f);
					affectedArea->ExpandToInclude(f->Envelope);
					added = true;
				}
			}
			sw->Start();
			ResumeChanges();
			sw->Stop();
			total->Stop();
			Debug::WriteLine("Geometry Intersection Time: " + sw->ElapsedMilliseconds);
			Debug::WriteLine("Total Intersection Time: " + total->ElapsedMilliseconds);
			return added;

		}

		void FilterCollection::Clear()
		{
			SetFilter(); // ensure the filter state matches this collection
			List<IFeature^> ^featureList = gcnew List<IFeature^>();
			for each (IFeature ^f in _filter) // modifying the same list we are enumerating causes an exception, even if we aren't deleting
			{
				featureList->Add(f);
			}
			SuspendChanges();
			for each (IFeature ^f in featureList)
			{
				Remove(f); // use the same code as remove, ignoring "false" returns
			}
			ResumeChanges();
		}

		bool FilterCollection::Contains(IFeature ^item)
		{
			IDrawnState ^previousState = _filter[item];
			if (_useSelection)
			{
				if (previousState->IsSelected != _selected)
				{
					return false;
				}
			}
			if (_useVisibility)
			{
				if (previousState->IsVisible != _visible)
				{
					return false;
				}
			}
			if (_useChunks)
			{
				if (previousState->Chunk != _chunk)
				{
					return false;
				}
			}
			if (_useCategory)
			{
				if (previousState->SchemeCategory != _category)
				{
					return false;
				}
			}
			// Contains is defined as "matching" all the criteria that we care about.
			return true;
		}

		void FilterCollection::CopyTo(array<IFeature^> ^array_Renamed, int arrayIndex)
		{
			SetFilter();
			int index = arrayIndex;
			for each (IFeature ^feature in _filter)
			{
				if (index > array_Renamed->GetUpperBound(0))
				{
					break;
				}
				array_Renamed[index] = feature;
			}
		}

		IEnumerator<IFeature^> ^FilterCollection::GetEnumerator()
		{
			SetFilter();
			return _filter->GetEnumerator();
		}

		System::Collections::IEnumerator ^FilterCollection::System_Collections_IEnumerable_GetEnumerator()
		{
			return GetEnumerator();
		}

		bool FilterCollection::Remove(IFeature ^item)
		{
			if (_isReadOnly)
			{
				throw gcnew ReadOnlyException();
			}
			if (Contains(item) == false)
			{
				return false;
			}

			IDrawnState ^previousState = _filter[item];
			IFeatureCategory ^cat = previousState->SchemeCategory;
			int chunk = previousState->Chunk;
			bool sel = previousState->IsSelected;
			bool vis = previousState->IsVisible;
			if (_activeType == FilterTypes::Category)
			{
				cat = _category != _filter->DefaultCategory ? _filter->DefaultCategory : nullptr;
			}
			if (_activeType == FilterTypes::Chunk)
			{
				// removing from a chunk effectively means setting to -1 so that it will not get drawn
				// until it is added to a chunk again.
				chunk = -1;
			}
			if (_activeType == FilterTypes::Selection)
			{
				sel = !_selected;
			}
			if (_activeType == FilterTypes::Visible)
			{
				vis = !_visible;
			}
			_filter[item] = gcnew DrawnState(cat, sel, chunk, vis);
			OnChanged();
			return true;

		}

		bool FilterCollection::RemoveRegion(IEnvelope ^region, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea)
		{
			SuspendChanges();
			bool removed = false;
			affectedArea = gcnew Envelope();

			auto query = from pair in _filter->DrawnStates where pair->Value->IsSelected select pair::Key;
			List<IFeature^> ^selectedFeatures = query->ToList();
			for each (IFeature ^f in selectedFeatures)
			{
				bool doRemove = false;
				if (_selectionMode == SelectionModes::IntersectsExtent)
				{
					if (region->Intersects(f->Envelope))
					{
						if (Remove(f))
						{
							removed = true;
							affectedArea->ExpandToInclude(f->Envelope);
						}
					}
				}
				else if (_selectionMode == SelectionModes::ContainsExtent)
				{
					if (region->Contains(f->Envelope))
					{
						if (Remove(f))
						{
							removed = true;
							affectedArea->ExpandToInclude(f->Envelope);
						}
					}
				}
				IPolygon ^reg = region->ToPolygon();
				IGeometry ^geom = Geometry::FromBasicGeometry(f->BasicGeometry);
				switch (_selectionMode)
				{
					case SelectionModes::Contains:
						if (region->Intersects(f->Envelope))
						{
							if (reg->Contains(geom))
							{
								doRemove = true;
							}
						}
						break;
					case SelectionModes::CoveredBy:
						if (reg->CoveredBy(geom))
						{
							doRemove = true;
						}
						break;
					case SelectionModes::Covers:
						if (reg->Covers(geom))
						{
							doRemove = true;
						}
						break;
					case SelectionModes::Disjoint:
						if (reg->Disjoint(geom))
						{
							doRemove = true;
						}
						break;
					case SelectionModes::Intersects:
						if (region->Intersects(f->Envelope))
						{
							if (reg->Intersects(geom))
							{
								doRemove = true;
							}
						}
						break;
					case SelectionModes::Overlaps:
						if (reg->Overlaps(geom))
						{
							doRemove = true;
						}
						break;
					case SelectionModes::Touches:
						if (reg->Touches(geom))
						{
							doRemove = true;
						}
						break;
					case SelectionModes::Within:
						if (reg->Within(geom))
						{
							doRemove = true;
						}
						break;
				}
				if (doRemove)
				{
					if (Remove(f))
					{
						affectedArea->ExpandToInclude(f->Envelope);
						removed = true;
					}
				}
			}
			ResumeChanges();
			return removed;
		}

		FeatureSet ^FilterCollection::ToFeatureSet()
		{
			FeatureSet ^fs = gcnew FeatureSet(ToList()); // the output features will be copied.
			if (fs->Features->Count == 0)
			{
				if (_filter->FeatureList->Count > 0)
				{
					fs->CopyTableSchema(_filter->FeatureList[0].ParentFeatureSet);
				}
			}
			return fs;
		}

		List<IFeature^> ^FilterCollection::ToList()
		{
			List<IFeature^> ^features = gcnew List<IFeature^>();
			for each (IFeature ^feature in this)
			{
				features->Add(feature);
			}
			return features;
		}

		FilterTypes FilterCollection::ActiveType::get()
		{
			return _activeType;
		}

		void FilterCollection::ActiveType::set(FilterTypes value)
		{
			_activeType = value;
		}

		int FilterCollection::Count::get()
		{
			SetFilter(); // not to worry, if the filter state doesn't change, then the count won't reset.

			return _filter->Count;
		}

		IEnvelope ^FilterCollection::Envelope::get()
		{
			if (_envelope == nullptr)
			{
				_envelope = GetEnvelope();
			}
			return _envelope;
		}

		void FilterCollection::Envelope::set(IEnvelope ^value)
		{
			_envelope = value;
		}

		IDrawingFilter ^FilterCollection::Filter::get()
		{
			return _filter;
		}

		IFeatureList ^FilterCollection::FeatureList::get()
		{
			return _filter->FeatureList;
		}

		bool FilterCollection::IsReadOnly::get()
		{
			return _isReadOnly;
		}

		void FilterCollection::IsReadOnly::set(bool value)
		{
			_isReadOnly = value;
		}

		IFeatureCategory ^FilterCollection::Category::get()
		{
			return _category;
		}

		void FilterCollection::Category::set(IFeatureCategory ^value)
		{
			_category = value;
		}

		int FilterCollection::Chunk::get()
		{
			return _chunk;
		}

		void FilterCollection::Chunk::set(int value)
		{
			_chunk = value;
		}

		bool FilterCollection::Selected::get()
		{
			return _selected;
		}

		void FilterCollection::Selected::set(bool value)
		{
			_selected = value;
		}

		SelectionModes FilterCollection::SelectionMode::get()
		{
			return _selectionMode;
		}

		void FilterCollection::SelectionMode::set(SelectionModes value)
		{
			_selectionMode = value;
		}

		bool FilterCollection::UseCategory::get()
		{
			return _useCategory;
		}

		void FilterCollection::UseCategory::set(bool value)
		{
			_useCategory = value;

		}

		bool FilterCollection::UseChunks::get()
		{
			return _useChunks;
		}

		void FilterCollection::UseChunks::set(bool value)
		{
			_useChunks = value;
		}

		bool FilterCollection::UseSelection::get()
		{
			return _useSelection;
		}

		void FilterCollection::UseSelection::set(bool value)
		{
			_useSelection = value;
		}

		bool FilterCollection::UseVisibility::get()
		{
			return _useVisibility;
		}

		void FilterCollection::UseVisibility::set(bool value)
		{
			_useVisibility = value;
		}

		bool FilterCollection::Visible::get()
		{
			return _visible;
		}

		void FilterCollection::Visible::set(bool value)
		{
			_visible = value;
		}

		void FilterCollection::OnChanged()
		{
			_envelope = nullptr; // invalidate the cached envelope
			Changeable::OnChanged();
		}

		IEnvelope ^FilterCollection::GetEnvelope()
		{
			IEnvelope ^env = gcnew Envelope();
			for each (IFeature ^f in this)
			{
				env->ExpandToInclude(f->Envelope);
			}
			return env;
		}

		void FilterCollection::SetFilter()
		{
			_filter->Chunk = _chunk;
			_filter->Category = _category;
			_filter->Selected = _selected;
			_filter->Visible = _visible;
			_filter->UseCategory = _useCategory;
			_filter->UseChunks = _useChunks;
			_filter->UseSelection = _useSelection;
			_filter->UseVisibility = _useVisibility;
		}
	}
}
