from CRABClient.UserUtilities import config
config = config()

# General settings
config.General.requestName = 'ZToEE_UL18_DYJets'
config.General.workArea = 'crab_projects'
config.General.transferOutputs = True
config.General.transferLogs = False

# Job type
config.JobType.pluginName = 'Analysis'
config.JobType.psetName = 'test_f51_cfg.py'  # your cmsRun config
config.JobType.outputFiles = ['f51_tree.root']

# Input dataset
config.Data.inputDataset = '/DYJetsToLL_M-50_TuneCP5_13TeV-madgraphMLM-pythia8/RunIISummer20UL18RECO-106X_upgrade2018_realistic_v11_L1v1_ext1-v1/AODSIM'
config.Data.inputDBS = 'global'

# Splitting strategy
config.Data.splitting = 'FileBased'
config.Data.unitsPerJob = 1  # 1 file per job
config.Data.totalUnits = 1000  # all files
config.Data.outLFNDirBase = '/store/user/tmenezes/14July_DYJetsToLL_f51/'  # CHANGE THIS!

config.Data.publication = False

# Site
#config.Site.storageSite = 'T2_CH_CERN'  # Change to your preferred T2
config.Site.storageSite = 'T3_CH_CERNBOX'
