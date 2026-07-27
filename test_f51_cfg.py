import FWCore.ParameterSet.Config as cms
from FWCore.ParameterSet.VarParsing import VarParsing
from Configuration.Eras.Era_Run2_2018_cff import Run2_2018

options = VarParsing("analysis")
options.setDefault("maxEvents", -1)
options.setDefault("outputFile", "f51_tree.root")
options.parseArguments()

process = cms.Process("F51", Run2_2018)

process.load("FWCore.MessageService.MessageLogger_cfi")
process.load("Configuration.StandardSequences.GeometryRecoDB_cff")
process.load("Configuration.StandardSequences.MagneticField_cff")
process.load("Configuration.StandardSequences.FrontierConditions_GlobalTag_cff")

from Configuration.AlCa.GlobalTag import GlobalTag

# Match the GlobalTag used to produce this UL18 AODSIM dataset.
process.GlobalTag = GlobalTag(
    process.GlobalTag,
    "106X_upgrade2018_realistic_v11_L1v1",
    ""
)

process.maxEvents = cms.untracked.PSet(
    input=cms.untracked.int32(options.maxEvents)
)

# CRAB will populate this from config.Data.inputDataset.
# For local tests, pass inputFiles=...
process.source = cms.Source(
    "PoolSource",
    fileNames=cms.untracked.vstring(options.inputFiles)
)

process.TFileService = cms.Service(
    "TFileService",
    fileName=cms.string(options.outputFile)
)

process.f51 = cms.EDAnalyzer("F51Analyzer")

process.p = cms.Path(process.f51)

process.options = cms.untracked.PSet(
    wantSummary=cms.untracked.bool(True)
)
