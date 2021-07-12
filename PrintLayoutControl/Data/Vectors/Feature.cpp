#include "Feature.h"
#include "IFeatureSet.h"
#include "ShapeRange.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Linq;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		Feature::Feature(IBasicGeometry ^geometry)
		{
			_basicGeometry = geometry;
			_dataRow = nullptr;
		}

		Feature::Feature(IBasicGeometry ^geometry, IFeatureSet ^parent)
		{
			_basicGeometry = geometry;
			_dataRow = parent->DataTable->NewRow();
			_envelopSource = CacheTypes::Dynamic;
			parent->Features->Add(this);
		}

		int Feature::CompareTo(IFeature ^other)
		{
			DataRow ^oDr = other->DataRow;
			if (_dataRow != nullptr && oDr != nullptr)
			{
				if (_dataRow->Table != nullptr && oDr->Table != nullptr)
				{
					int myIndex = _dataRow->Table->Columns->IndexOf(ComparisonField);
					int oIndex = oDr->Table->Columns->IndexOf(ComparisonField);
					IComparable ^c = dynamic_cast<IComparable^>(_dataRow[myIndex]);
					if (c != nullptr)
					{
						return c->CompareTo(oDr[oIndex]);
					}
				}

			}

			int myFID = FID;
			int oFID = other->FID;
			return myFID.CompareTo(oFID);

		}

		Feature::Feature()
		{
			_dataRow = nullptr;
			_basicGeometry = nullptr;
			_envelopSource = CacheTypes::Cached;
		}

		Feature::Feature(FeatureTypes ^featureType, IEnumerable<Coordinate^> ^coordinates)
		{
			switch (featureType)
			{
				case FeatureTypes::Line:
					_dataRow = nullptr;
					_basicGeometry = gcnew LineString(coordinates);
					_envelopSource = CacheTypes::Dynamic;
					break;
				case FeatureTypes::MultiPoint:
					_dataRow = nullptr;
					_basicGeometry = gcnew MultiPoint(coordinates);
					_envelopSource = CacheTypes::Dynamic;
					break;
				case FeatureTypes::Point:
					_dataRow = nullptr;
					_basicGeometry = gcnew Point(coordinates->First());
					_envelopSource = CacheTypes::Dynamic;
					break;
				case FeatureTypes::Polygon:
					_dataRow = nullptr;
					_basicGeometry = gcnew Polygon(coordinates);
					_envelopSource = CacheTypes::Dynamic;
					break;
			}
		}

		IBasicGeometry ^Feature::GetBasicGeometryN(int index)
		{
			return _basicGeometry->GetBasicGeometryN(index);
		}

		Feature ^Feature::Copy()
		{
			Feature ^clone = safe_cast<Feature^>(MemberwiseClone());
			clone->BasicGeometry = BasicGeometry->Copy();
			clone->Envelope = Envelope->Copy();
			DataTable ^table = ParentFeatureSet->DataTable;
			clone->_dataRow = table->NewRow();
			if (DataRow != nullptr)
			{
				for (int I = 0; I < ParentFeatureSet->DataTable->Columns->Count; I++)
				{
					clone->_dataRow[I] = DataRow[I];
				}
			}
			return clone;
		}

		IFeature ^Feature::IFeature_Copy()
		{
			return Copy();
		}

		void Feature::CopyAttributes(IFeature ^source)
		{

			if (source->DataRow == nullptr)
			{
				return;
			}
			for (int I = 0; I < ParentFeatureSet->DataTable->Columns->Count; I++)
			{
				String ^name = ParentFeatureSet->DataTable->Columns[I].ColumnName;
				if (source->ParentFeatureSet->DataTable->Columns->Contains(name))
				{
					_dataRow[I] = source->DataRow[name];
				}
			}
		}

		Object ^Feature::Clone()
		{
			Feature ^clone = safe_cast<Feature^>(MemberwiseClone());
			OnCopy(clone);
			return clone;
		}

		void Feature::OnCopy(Feature ^copy)
		{
			copy->Envelope = Envelope->Copy();
			copy->BasicGeometry = _basicGeometry->Copy();
			// This provides an overrideable interface for modifying the copy behavior.
		}

		void Feature::UpdateEnvelope()
		{
			if (_basicGeometry == nullptr)
			{
				return;
			}
			_basicGeometry->UpdateEnvelope();
			_envelope = _basicGeometry->Envelope;
		}

		String ^Feature::ExportToGML()
		{
			return _basicGeometry->ExportToGML();
		}

		array<Byte> ^Feature::ToBinary()
		{
			return _basicGeometry->ToBinary();
		}

		IBasicGeometry ^Feature::BasicGeometry::get()
		{
			return _basicGeometry;
		}

		void Feature::BasicGeometry::set(IBasicGeometry ^value)
		{
			_basicGeometry = value;
			EnvelopeSource = CacheTypes::Cached;

		}

		int Feature::ContentLength::get()
		{
			return _contentLength;
		}

		void Feature::ContentLength::set(int value)
		{
			_contentLength = value;
		}

		IList<Coordinate^> ^Feature::Coordinates::get()
		{
			if (_basicGeometry == nullptr)
			{
				return nullptr;
			}
			return _basicGeometry->Coordinates;
		}

		void Feature::Coordinates::set(IList<Coordinate^> ^value)
		{
			if (_basicGeometry == nullptr)
			{
				return;
			}
			_basicGeometry->Coordinates = value;
		}

		DataRow ^Feature::DataRow::get()
		{
			if (_dataRow == nullptr)
			{
				// TO DO: Read based on FID.  This would not be used in the ShapefileEditor
				// but would enable dynamic loading of data rows.
				// ParentFeatureSet.FillAttributes();
			}
			return _dataRow;
		}

		void Feature::DataRow::set(DataRow ^value)
		{
			_dataRow = value;
		}

		IEnvelope ^Feature::Envelope::get()
		{
			if (_envelopSource == CacheTypes::Cached && _envelope != nullptr)
			{
				return _envelope;
			}
			if (BasicGeometry == nullptr)
			{
				return _envelope;
			}
			_envelope = BasicGeometry->Envelope;
			return _envelope;
		}

		void Feature::Envelope::set(IEnvelope ^value)
		{
			// Setting the geometry envelope may not even be possible. Setting this automatically caches an envelope.
			_envelopSource = CacheTypes::Cached;
			_envelope = value;

		}

		CacheTypes Feature::EnvelopeSource::get()
		{
			return _envelopSource;
		}

		void Feature::EnvelopeSource::set(CacheTypes value)
		{
			_envelopSource = value;
			if (_basicGeometry != nullptr)
			{
				_envelope = _envelopSource == CacheTypes::Dynamic ? _basicGeometry->Envelope : _basicGeometry->Envelope->Copy();
			}
			else
			{
				_envelope = gcnew Envelope();
			}
		}

		FeatureTypes ^Feature::FeatureType::get()
		{
			if (_basicGeometry == nullptr)
			{
				return FeatureTypes::Unspecified;
			}
			return _basicGeometry->FeatureType;
		}

		int Feature::FID::get()
		{
			return _parentFeatureSet->Features->IndexOf(this);
		}

		String ^Feature::GeometryType::get()
		{
			if (_basicGeometry == nullptr)
			{
				return "";
			}
			return _basicGeometry->GeometryType;
		}

		int Feature::NumGeometries::get()
		{
			if (_basicGeometry == nullptr)
			{
				return 0;
			}
			return _basicGeometry->NumGeometries;
		}

		int Feature::NumParts::get()
		{
			if (_numPartsSource == CacheTypes::Cached)
			{
				return _numParts;
			}
			int count = 0;

			if (_basicGeometry->FeatureType != FeatureTypes::Polygon)
			{
				return _basicGeometry->NumGeometries;
			}
			IBasicPolygon ^p = dynamic_cast<IBasicPolygon^>(_basicGeometry);
			if (p == nullptr)
			{
				// we have a multi-polygon situation
				for (int i = 0; i < _basicGeometry->NumGeometries; i++)
				{
					p = dynamic_cast<IBasicPolygon^>(_basicGeometry->GetBasicGeometryN(i));
					if (p == nullptr)
					{
						continue;
					}
					count += 1; // Shell
					count += p->NumHoles; // Holes
				}
			}
			else
			{
				// The feature is a polygon, not a multi-polygon
				count += 1; // Shell
				count += p->NumHoles; // Holes
			}
			return count;
		}

		void Feature::NumParts::set(int value)
		{
			_numParts = value;
			_numPartsSource = CacheTypes::Cached;
		}

		CacheTypes Feature::NumPartsSource::get()
		{
			return _numPartsSource;
		}

		void Feature::NumPartsSource::set(CacheTypes value)
		{
			_numPartsSource = value;
		}

		int Feature::NumPoints::get()
		{
			if (_basicGeometry == nullptr)
			{
				return 0;
			}
			return _basicGeometry->NumPoints;
		}

		int Feature::RecordNumber::get()
		{
			return _recordNumber;
		}

		void Feature::RecordNumber::set(int value)
		{
			_recordNumber = value;
		}

		Int64 Feature::Offset::get()
		{
			return _offset;
		}

		void Feature::Offset::set(Int64 value)
		{
			_offset = value;
		}

		IFeatureSet ^Feature::ParentFeatureSet::get()
		{
			return _parentFeatureSet;
		}

		void Feature::ParentFeatureSet::set(IFeatureSet ^value)
		{
			_parentFeatureSet = value;
		}

		ShapeTypes Feature::ShapeType::get()
		{
			return _shapeType;
		}

		void Feature::ShapeType::set(ShapeTypes value)
		{
			_shapeType = value;
		}

		ShapeRange ^Feature::ShapeIndex::get()
		{
			return _shapeIndex;
		}

		void Feature::ShapeIndex::set(ShapeRange ^value)
		{
			_shapeIndex = value;
		}
	}
}
