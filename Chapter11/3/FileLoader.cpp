#include "FileLoader.h"
#include<DxLib.h>
#include<cassert>
#include<algorithm>
#include<filesystem>

std::wstring FileLoader::GetResourcePath(const std::wstring& path)
{
	// この章で追加した素材はプロジェクト内の resource に置く
	const std::wstring localPath = L"resource/" + path;
	std::error_code error;
	if (std::filesystem::is_regular_file(localPath, error)) {
		return localPath;
	}
	return L"../resource/" + path;
}
FileLoader::Asset::~Asset()
{
	//アセットが削除されるときにハンドルも自動削除しておく
	switch (fileType) {
	case FileType::graphic:
		DeleteGraph(handle);
		break;
	case FileType::sound:
		DeleteSoundMem(handle);
		break;
	default:
		break;
	}
}

int FileLoader::LoadGraph(const std::wstring& localPath, AssetType type)
{
	//ロード済みのアセット
	if (assets_.contains(localPath)) {
		return assets_[localPath]->handle;
	}
	const auto fullPath = GetResourcePath(localPath);
	
	//まだロード済みではないアセット
	int h = DxLib::LoadGraph(fullPath.c_str());
	assert(h>=0);
	auto asset = std::make_shared<Asset>();
	asset->fileType = FileType::graphic;
	asset->type = type;//continuosかtemporaryか
	asset->handle = h;//ファイルハンドル
	assets_[localPath] = asset;
	return h;
}

int FileLoader::LoadSound(const std::wstring& localPath, AssetType type)
{
	if (assets_.contains(localPath)) {//もしロード済みなら
		return assets_[localPath]->handle;//そのハンドルを返す
	}
	const auto fullPath = GetResourcePath(localPath);
	
	//まだロード済みではないなら、ロードして登録そしてハンドルを返す
	auto asset=std::make_shared<Asset>();
	auto h = LoadSoundMem(fullPath.c_str());
	assert(h >= 0);
	asset->handle = h;
	asset->type = type;
	asset->fileType = FileType::sound;
	ChangeVolumeSoundMem(soundVolume_ * 255 / 100, h);
	assets_[localPath] = asset;
	return h;
}

void FileLoader::SetSoundsVolume(int volume)
{
	soundVolume_ = std::clamp(volume, 0, 100);
	for (const auto& entry : assets_) {
		const auto& asset = entry.second;
		if (asset->fileType == FileType::sound) {
			ChangeVolumeSoundMem(soundVolume_ * 255 / 100, asset->handle);
		}
	}
}

void FileLoader::DeleteTemporaryAssets()
{
	std::erase_if(assets_,
					[](const auto& asset) {
						return asset.second->type == AssetType::temporary;//一時オブジェクトだったら削除対象
					});
}
