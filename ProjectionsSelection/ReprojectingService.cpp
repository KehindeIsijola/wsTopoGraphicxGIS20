using namespace System;

#include "ReprojectingService.h"

TestingResult ReprojectingService::Reproject(ILayerSource ^layer, ILayerSource ^%newLayer, ISpatialReference ^projection, TesterReportForm ^report)
{
	if (layer->SeekSubstituteFile(projection, newLayer))
	{
		return TestingResult::Substituted;
	}

	String ^newFilename = ProjectionHelper::FilenameWithProjectionSuffix(layer->Filename, layer->Projection, projection);
	newFilename = GetSafeNewName(newFilename);

	switch (layer->LayerType)
	{
		case LayerType::Shapefile:
			newLayer = Reproject(dynamic_cast<IFeatureSet^>(layer), projection, newFilename);
			break;
		case LayerType::Grid:
			newLayer = Reproject(dynamic_cast<GridSource^>(layer), projection, newFilename);
			break;
		case LayerType::Image:
			newLayer = Reproject(dynamic_cast<BitmapSource^>(layer), projection, newFilename);
			break;
	}
	return newLayer != nullptr ? TestingResult::Ok : TestingResult::Error;
}

IFeatureSet ^ReprojectingService::Reproject(IFeatureSet ^fsSource, ISpatialReference ^newProjection, String ^saveAsFilename)
{
	int count;

	auto fs = fsSource->Reproject(newProjection, count);

	if (fs == nullptr)
	{
		Logger::Current->Warn("Failed to reproject vector datasource: " + fsSource->LastError);
		return nullptr;
	}

	if (count == fsSource->Features->Count)
	{
		bool result = fs->SaveAs(saveAsFilename);
		if (!result)
		{
			Logger::Current->Warn("Failed to save reprojected shapefile: " + fs->LastError);
			fs->Close();
			return nullptr;
		}

		Logger::Current->Info("Vector datasource is reprojected: " + saveAsFilename);
		return fs;
	}

	Logger::Current->Warn("Not all features of the datasource were reprojected. The results are discarded.");

	fs->Close();
	return nullptr;
}

GridSource ^ReprojectingService::Reproject(GridSource ^grid, ISpatialReference ^newProjection, String ^saveAsFilename)
{
	if (GdalUtils::Instance->WarpRaster(grid->Filename, saveAsFilename, newProjection))
	{
		//gridNew.AssignNewProjection(newProjection.ExportToProj4());
		return gcnew GridSource(saveAsFilename);
	}

	Logger::Current->Warn("Failed to warp raster datasource: " + grid->Filename);
	return nullptr;
}

IImageSource ^ReprojectingService::Reproject(IImageSource ^image, ISpatialReference ^projection, String ^saveAsFilename)
{
	if (GdalUtils::Instance->WarpRaster(image->Filename, saveAsFilename, projection))
	{
		return BitmapSource->Open(saveAsFilename, false);
	}

	Logger::Current->Warn("Failed to warp raster datasource: " + image->Filename);
	return nullptr;
}

String ^ReprojectingService::GetSafeNewName(String ^filename)
{
	int index = 0;
	String ^testName = filename;

	while (File::Exists(testName))
	{
		testName = Path::GetFileNameWithoutExtension(filename) + "_" + index + Path::GetExtension(filename);
		index++;
	}

	return testName;
}