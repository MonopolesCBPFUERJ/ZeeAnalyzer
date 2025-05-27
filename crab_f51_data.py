from CRABClient.UserUtilities import config
config = config()

config.General.requestName = 'f51_EGamma_Run2018B_AOD_UL_JSON'
config.General.workArea = 'crab_projects'
config.General.transferOutputs = True
config.General.transferLogs = False

# CMSSW job configuration
config.JobType.pluginName = 'Analysis'
config.JobType.psetName = 'test_f51_data_cfg.py'
config.JobType.outputFiles = ['f51_data_aod.root']

# EGamma AOD dataset (Run2018D)
config.Data.inputDataset = '/EGamma/Run2018B-15Feb2022_UL2018-v1/AOD'
config.Data.inputDBS = 'global'

# Use certified lumi mask from 2018 Legacy campaign
config.Data.lumiMask = 'Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt'  # Must be in the local dir

# Data splitting
config.Data.splitting = 'LumiBased'
config.Data.unitsPerJob = 30  # Approx. 30 lumi sections per job
config.Data.totalUnits = 50000  # Only 100 files


# Output location on EOS CERNBox
config.Data.outLFNDirBase = '/store/user/tmenezes/EGammaRun20UL18B_f51/'
config.Data.publication = False

# Site to write to
config.Site.storageSite = 'T3_CH_CERNBOX'
