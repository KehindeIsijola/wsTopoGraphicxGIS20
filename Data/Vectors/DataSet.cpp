using namespace System;

#include "DataSet.h"

using namespace TopoGraphicxGIS::Projections;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		DataSet::DataSet()
		{

		}

		void DataSet::Close()
		{
			if (_internalDataSet != nullptr)
			{
				_internalDataSet->Close();
			}
		}

		String ^DataSet::Name::get()
		{
			if (_internalDataSet != nullptr)
			{
				return _internalDataSet->Name;
			}
			return _name;
		}

		void DataSet::Name::set(String ^value)
		{
			if (_internalDataSet != nullptr)
			{
				_internalDataSet->Name = value;
				return;
			}
			_name = value;

		}

		ProjectionInfo ^DataSet::Projection::get()
		{
			if (_internalDataSet != nullptr)
			{
				return _internalDataSet->Projection;
			}
			return _projection;
		}

		void DataSet::Projection::set(ProjectionInfo ^value)
		{
			if (_internalDataSet != nullptr)
			{
				_internalDataSet->Projection = value;
				return;
			}
			_projection = value;
		}

		TopoGraphicxGIS::Data::SpaceTimeSupport DataSet::SpaceTimeSupport::get()
		{
			if (_internalDataSet != nullptr)
			{
				return _internalDataSet->SpaceTimeSupport;
			}
			return _spaceTimeSupport;
		}

		void DataSet::SpaceTimeSupport::set(TopoGraphicxGIS::Data::SpaceTimeSupport value)
		{
			if (_internalDataSet != nullptr)
			{
				_internalDataSet->SpaceTimeSupport = value;
				return;
			}
			_spaceTimeSupport = value;
		}

		String ^DataSet::TypeName::get()
		{
			if (_internalDataSet != nullptr)
			{
				return _internalDataSet->TypeName;
			}
			return _typeName;
		}

		void DataSet::TypeName::set(String ^value)
		{
			if (_internalDataSet != nullptr)
			{
				_internalDataSet->TypeName = value;
				return;
			}
			_typeName = value;
		}

		IDataSet ^DataSet::InternalDataSet::get()
		{
			return _internalDataSet;
		}

		void DataSet::InternalDataSet::set(IDataSet ^value)
		{
			_internalDataSet = value;
		}
	}
}
