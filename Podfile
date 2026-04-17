platform :osx, '10.14'

project 'CardGameMac', {
  'Debug' => :debug,
  'Release' => :release,
}

target 'CardGameMac' do
  pod 'Cocos2d-x', :podspec => 'https://raw.githubusercontent.com/cocos-creator/cocos2d-x-samples/master Cocos2d-x/Cocos2d-x.podspec'
end

post_install do |installer|
  installer.pods_project.targets.each do |target|
    target.build_configurations.each do |config|
      config.build_settings['MACOSX_DEPLOYMENT_TARGET'] = '10.14'
    end
  end
end
