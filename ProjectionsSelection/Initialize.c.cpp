using namespace System;

#include "Initialize.cpp"

bool <missing_class_definition>::Initialize()
{
	String ^path = Path::GetDirectoryName(Application->ExecutablePath) + R"(\Projections\)";
	if (!Directory::Exists(path))
	{
		MessageBox::Show("EPSG Reference folder isn't found: " + path + Environment::NewLine + "Application is closing...");
		return false;
	}

	array<String^> ^files = Directory::GetFiles(path, "*.db3");
	if (files->Length != 1)
	{
		MessageBox::Show("A single EPSG database is expected. " + files->Length.ToString() + " databases are found." + Environment::NewLine + "Path : " + path + Environment::NewLine + "Application is closing...");
		return false;
	}
	else
	{
		this->projectionTreeView1->Initialize(files[0], nullptr);
		int gcsCount, pcsCount;
		this->projectionTreeView1.RefreshList(gcsCount,pcsCount);
		this->UpdateStatusBar(gcsCount, pcsCount);
	}

	axMap1::LoadStateFromExeName(Application->ExecutablePath);
	return true;
}