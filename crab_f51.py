from CRABClient.UserUtilities import config

config = config()

# General settings
config.General.requestName = "20July_UL18_DYJets"
config.General.workArea = "crab_projects"
config.General.transferOutputs = True
config.General.transferLogs = False

# Job type
config.JobType.pluginName = "Analysis"
config.JobType.psetName = "test_f51_cfg.py"

# Do not specify outputFiles:
# TFileService output is automatically detected by CRAB.

# Input dataset
config.Data.inputDataset = (
    "/DYJetsToLL_M-50_TuneCP5_13TeV-madgraphMLM-pythia8/"
    "RunIISummer20UL18RECO-"
    "106X_upgrade2018_realistic_v11_L1v1_ext1-v1/"
    "AODSIM"
)
config.Data.inputDBS = "global"

# Splitting
config.Data.splitting = "FileBased"
config.Data.unitsPerJob = 1

# Do not set totalUnits if you intend to process every file.
# config.Data.totalUnits = 1000

config.Data.outLFNDirBase = "/store/user/tmenezes/20July_DYJetsToLL_f51"

config.Data.outputDatasetTag = config.General.requestName
config.Data.publication = False

# Output destination
config.Site.storageSite = "T3_CH_CERNBOX"
