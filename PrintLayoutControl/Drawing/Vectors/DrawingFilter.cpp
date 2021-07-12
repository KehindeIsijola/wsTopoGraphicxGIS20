#include "DrawingFilter.h"
#include "IFeatureScheme.h"
#include "IDrawnState.h"
#include "IFeatureCategory.h"
#include "DrawnState.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;
using namespace System::Linq;
using namespace TopoGraphicxGIS::Data;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		DrawingFilter::DrawingFilter(IFeatureList ^features, IFeatureScheme ^scheme)
		{
			_useChunks = false;
			_chunkSize = -1;
			Configure(features, scheme);
		}

		DrawingFilter::DrawingFilter(IFeatureList ^features, IFeatureScheme ^scheme, int chunkSize)
		{
			_useChunks = true;
			_chunkSize = chunkSize;
			Configure(features, scheme);
		}

		void DrawingFilter::Configure(IFeatureList ^features, IFeatureScheme ^scheme)
		{
			_featureList = features;
			_scheme = scheme;
			//features.FeatureAdded += new EventHandler<FeatureEventArgs>(features_FeatureAdded);
			//features.FeatureRemoved += new EventHandler<FeatureEventArgs>(features_FeatureRemoved);

		}

		Object ^DrawingFilter::Clone()
		{
			return MemberwiseClone();
		}

		void DrawingFilter::ApplyScheme(IFeatureScheme ^scheme)
		{
			_scheme = scheme;
			if (_isInitialized == false)
			{
				DoInitialize();
			}

			List<DataTable^> ^tables = gcnew List<DataTable^>(); // just in case there is more than one table somehow
			List<DataRow^> ^allRows = gcnew List<DataRow^>();
			List<DataTable^> ^tempList = gcnew List<DataTable^>();
			bool containsFID = false;
			IEnumerable<IFeatureCategory^> ^categories = _scheme->GetCategories();

			for each (auto category in categories)
			{
				if (category->FilterExpression != nullptr && category->FilterExpression->Contains("[FID]"))
				{
					containsFID = true;
				}
			}
			for each (IFeature ^f in _featureList)
			{

				if (f->DataRow == nullptr)
				{
					f->ParentFeatureSet.FillAttributes();
				}


				if (f->DataRow != nullptr)
				{
					DataTable ^t = f->DataRow.Table;
					if (tables->Contains(t) == false)
					{
						tables->Add(t);
						if (containsFID && t->Columns->Contains("FID") == false)
						{
							f->ParentFeatureSet.AddFid();
							tempList->Add(t);
						}
					}
					allRows->Add(f->DataRow);
				}
				_drawnStates[f]->SchemeCategory = nullptr;
			}
			for each (IFeatureCategory ^cat in categories)
			{

				for each (DataTable ^dt in tables)
				{
					array<DataRow^> ^rows = dt->Select(cat->FilterExpression);

					for each (DataRow ^dr in rows)
					{
						int index = allRows->IndexOf(dr);
						if (index != -1)
						{
							_drawnStates[_featureList[index]]->SchemeCategory = cat;
						}
					}
				}
			}
			for each (DataTable ^table in tempList)
			{
				table->Columns->Remove("FID");
			}
		}

		IDrawnState ^DrawingFilter::GetDefaultState(int index)
		{
			if (_useChunks)
			{
				return gcnew DrawnState(_scheme->GetCategories()->First(), false, index / _chunkSize, true);
			}
			return gcnew DrawnState(_scheme->GetCategories()->First(), false, 0, true);
		}

		IEnumerator<IFeature^> ^DrawingFilter::GetEnumerator()
		{
			if (_isInitialized == false)
			{
				DoInitialize();
			}

			Func<IDrawnState^, bool> ^alwaysTrue = gcnew System::Func<IDrawnState^, bool>(this, &DrawingFilter::AnonymousMethod1);
			Func<IDrawnState^, bool> ^visConstraint = alwaysTrue; // by default, don't test visibility
			Func<IDrawnState^, bool> ^selConstraint = alwaysTrue; // by default, don't test selection
			Func<IDrawnState^, bool> ^catConstraint = alwaysTrue; // by default, don't test category
			Func<IDrawnState^, bool> ^chunkConstraint = alwaysTrue; // by default, don't test chunk
			if (_useVisibility)
			{
				visConstraint = gcnew System::Func<IDrawnState^, bool>(this, &DrawingFilter::AnonymousMethod2);
			}
			if (_useChunks)
			{
				chunkConstraint = gcnew System::Func<IDrawnState^, bool>(this, &DrawingFilter::AnonymousMethod3);
			}
			if (_useSelection)
			{
				selConstraint = gcnew System::Func<IDrawnState^, bool>(this, &DrawingFilter::AnonymousMethod4);
			}
			if (_useCategory)
			{
				catConstraint = gcnew System::Func<IDrawnState^, bool>(this, &DrawingFilter::AnonymousMethod5);
			}

//C# TO C++ CONVERTER TODO TASK: Lambda expressions and anonymous methods are not converted by C# to C++ Converter if local variables of the outer method are referenced within the anonymous method:
			Func<IDrawnState^, bool> ^constraint = (drawnState) =>
			{
				return selConstraint(drawnState) && chunkConstraint(drawnState) && catConstraint(drawnState) && visConstraint(drawnState);
			};

			auto query = from kvp in _drawnStates where constraint(kvp->Value) select kvp::Key;
			query->Count();
			return query->GetEnumerator();
		}

		void DrawingFilter::AnonymousMethod1(Object ^drawnState)
		{
			true;
		}

		Func ^DrawingFilter::AnonymousMethod2(Object ^drawnState)
		{
			return drawnState->IsVisible == _visible;
		}

		Func ^DrawingFilter::AnonymousMethod3(Object ^drawnState)
		{
			return drawnState->Chunk == _chunk;
		}

		Func ^DrawingFilter::AnonymousMethod4(Object ^drawnState)
		{
			return drawnState->IsSelected == _selected;
		}

		Func ^DrawingFilter::AnonymousMethod5(Object ^drawnState)
		{
			return drawnState->SchemeCategory == _category;
		}

		System::Collections::IEnumerator ^DrawingFilter::System_Collections_IEnumerable_GetEnumerator()
		{
			return GetEnumerator();
		}

		void DrawingFilter::Invalidate()
		{
			_isInitialized = false;
		}

		IFeatureCategory ^DrawingFilter::Category::get()
		{
			return _category;
		}

		void DrawingFilter::Category::set(IFeatureCategory ^value)
		{
			if (_category != value)
			{
				_countIsValid = false;
			}
			_category = value;
		}

		int DrawingFilter::Chunk::get()
		{
			return _chunk;
		}

		void DrawingFilter::Chunk::set(int value)
		{
			if (_chunk != value)
			{
				_countIsValid = false;
			}
			_chunk = value;
		}

		int DrawingFilter::ChunkSize::get()
		{
			return _chunkSize;
		}

		void DrawingFilter::ChunkSize::set(int value)
		{
			if (_chunkSize != value)
			{
				_chunkSize = value;
				UpdateChunks();
			}
		}

		int DrawingFilter::Count::get()
		{
			if (_countIsValid)
			{
				return _count;
			}
			IEnumerator<IFeature^> ^en = GetEnumerator();
			_count = 0;
			while (en->MoveNext())
			{
				_count++;
			}
			_countIsValid = true;
			return _count;
		}

		IFeatureCategory ^DrawingFilter::DefaultCategory::get()
		{
			return _scheme->GetCategories()->First();
		}

		IDictionary<IFeature^, IDrawnState^> ^DrawingFilter::DrawnStates::get()
		{
			return _drawnStates;
		}

		IFeatureList ^DrawingFilter::FeatureList::get()
		{
			return _featureList;
		}

		int DrawingFilter::NumChunks::get()
		{
			if (_useChunks)
			{
				return Convert::ToInt32(Math::Ceiling(_featureList->Count / safe_cast<double>(_chunkSize)));
			}
			return 1;
		}

		bool DrawingFilter::Selected::get()
		{
			return _selected;
		}

		void DrawingFilter::Selected::set(bool value)
		{
			if (_selected != value)
			{
				_countIsValid = false;
				_selected = value;
			}
		}

		IDrawnState ^DrawingFilter::default::get(IFeature ^key)
		{
			if (_isInitialized == false)
			{
				DoInitialize();
			}
			if (_drawnStates == nullptr)
			{
				return nullptr;
			}
			return _drawnStates[key];
		}

		void DrawingFilter::default::set(IFeature ^key, IDrawnState ^value)
		{
			if (_isInitialized == false)
			{
				DoInitialize();
			}
			// this will cause an exception if _drawnStates is null, but that might be what is needed
			if (_drawnStates[key] != value)
			{
				_countIsValid = false;
			}
			_drawnStates[key] = value;
		}

		IDrawnState ^DrawingFilter::default::get(int index)
		{
			if (_isInitialized == false)
			{
				DoInitialize();
			}
			return _drawnStates[_featureList[index]];
		}

		void DrawingFilter::default::set(int index, IDrawnState ^value)
		{
			if (_isInitialized == false)
			{
				DoInitialize();
			}
			if (_drawnStates[_featureList[index]] != value)
			{
				_countIsValid = false;
			}
			_drawnStates[_featureList[index]] = value;
		}

		bool DrawingFilter::UseCategory::get()
		{
			return _useCategory;
		}

		void DrawingFilter::UseCategory::set(bool value)
		{
			if (_useCategory != value)
			{
				_countIsValid = false;
			}
			_useCategory = value;

		}

		bool DrawingFilter::UseChunks::get()
		{
			return _useChunks;
		}

		void DrawingFilter::UseChunks::set(bool value)
		{
			if (_useChunks != value)
			{
				_countIsValid = false;
			}
			_useChunks = value;
		}

		bool DrawingFilter::UseSelection::get()
		{
			return _useSelection;
		}

		void DrawingFilter::UseSelection::set(bool value)
		{
			if (_useSelection != value)
			{
				_countIsValid = false;
			}
			_useSelection = value;
		}

		bool DrawingFilter::UseVisibility::get()
		{
			return _useVisibility;
		}

		void DrawingFilter::UseVisibility::set(bool value)
		{
			if (_useVisibility != value)
			{
				_countIsValid = false;
			}
			_useVisibility = value;
		}

		bool DrawingFilter::Visible::get()
		{
			return _visible;
		}

		void DrawingFilter::Visible::set(bool value)
		{
			if (_visible != value)
			{
				_countIsValid = false;
			}
			_visible = value;
		}

		void DrawingFilter::OnInitialize()
		{
			_isInitialized = true;
			Initialized(this, gcnew EventArgs());
		}

		void DrawingFilter::DoInitialize()
		{
			_drawnStates = gcnew Dictionary<IFeature^, IDrawnState^>();
			for (int i = 0; i < _featureList->Count; i++)
			{
				_drawnStates->Add(KeyValuePair<IFeature^, IDrawnState^>(_featureList[i], GetDefaultState(i)));
			}
			OnInitialize();
		}

		void DrawingFilter::UpdateChunks()
		{
			for (int i = 0; i < _featureList->Count; i++)
			{
				_drawnStates[_featureList[i]]->Chunk = i / _chunkSize;
			}
		}
	}
}
