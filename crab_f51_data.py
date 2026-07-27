from CRABClient.UserUtilities import config

config = config()


# ----------------------------------------------------------------------
# General
# ----------------------------------------------------------------------

config.General.requestName = "21July_F51_EGamma_Run2018B_UL2018"
config.General.workArea = "crab_projects"
config.General.transferOutputs = True
config.General.transferLogs = False


# ----------------------------------------------------------------------
# CMSSW job
# ----------------------------------------------------------------------

config.JobType.pluginName = "Analysis"
config.JobType.psetName = "test_f51_data_cfg.py"

# Do not specify outputFiles for a TFileService output.
# CRAB discovers f51_tree.root automatically.
#
# If automatic output collection causes a problem with your older client,
# use the following matching name:
#
# config.JobType.outputFiles = ["f51_tree.root"]


# ----------------------------------------------------------------------
# Input data
# ----------------------------------------------------------------------

config.Data.inputDataset = (
    "/EGamma/"
    "Run2018B-15Feb2022_UL2018-v1/"
    "AOD"
)

config.Data.inputDBS = "global"


# Certified good-luminosity JSON
config.Data.lumiMask = (
    "Cert_314472-325175_13TeV_"
    "Legacy2018_Collisions18_JSON.txt"
)


# ----------------------------------------------------------------------
# Splitting
# ----------------------------------------------------------------------

config.Data.splitting = "LumiBased"

# Target approximately 30 luminosity sections per job.
config.Data.unitsPerJob = 30

# Omit totalUnits to process every certified lumi in this dataset.
#
# For a small test submission, you could temporarily use:
# config.Data.totalUnits = 300


# ----------------------------------------------------------------------
# Output
# ----------------------------------------------------------------------

config.Data.outLFNDirBase = (
    "/store/user/tmenezes/"
    "21July_F51_EGamma_Run2018B_UL2018"
)

config.Data.publication = False

# Optional but useful even without publication
config.Data.outputDatasetTag = (
    config.General.requestName
)


# ----------------------------------------------------------------------
# Storage site
# ----------------------------------------------------------------------

config.Site.storageSite = "T3_CH_CERNBOX"
