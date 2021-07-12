#include "GeographicCS.h"

GeographicCs::GeographicCs()
{
	Projections = gcnew List<IProjectedCs^>();
}

ProjectedCs ^GeographicCs::ProjectionByCode(int pcsCode)
{
	if (_dctProjections == nullptr)
	{
		_dctProjections = gcnew Hashtable();
		for each (IProjectedCs ^pcs in Projections)
		{
			_dctProjections->Add(pcs->Code, pcs);
		}
	}

	if (_dctProjections->ContainsKey(pcsCode))
	{
		return safe_cast<ProjectedCs^>(_dctProjections[pcsCode]);
	}

	return nullptr;
}