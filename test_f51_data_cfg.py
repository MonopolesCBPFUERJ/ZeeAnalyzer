import FWCore.ParameterSet.Config as cms

from FWCore.ParameterSet.VarParsing import VarParsing
from Configuration.Eras.Era_Run2_2018_cff import Run2_2018


# Command-line options
options = VarParsing("analysis")
options.setDefault("maxEvents", -1)
options.setDefault("outputFile", "f51_tree.root")
options.parseArguments()


# 2018 data process
process = cms.Process("F51", Run2_2018)


# Standard services and detector conditions
process.load("FWCore.MessageService.MessageLogger_cfi")
process.load("Configuration.StandardSequences.GeometryRecoDB_cff")
process.load("Configuration.StandardSequences.MagneticField_cff")
process.load(
    "Configuration.StandardSequences.FrontierConditions_GlobalTag_cff"
)


# GlobalTag for Run-2 collision data
from Configuration.AlCa.GlobalTag import GlobalTag
from Configuration.AlCa.autoCond import autoCond

process.GlobalTag = GlobalTag(
    process.GlobalTag,
    autoCond["run2_data"],
    ""
)


# Number of events
# CRAB handles the actual event/lumi assignment.
process.maxEvents = cms.untracked.PSet(
    input=cms.untracked.int32(options.maxEvents)
)


# CRAB supplies the input files automatically.
# For a local test, pass inputFiles=root://...
process.source = cms.Source(
    "PoolSource",
    fileNames=cms.untracked.vstring(options.inputFiles)
)


# ROOT output
process.TFileService = cms.Service(
    "TFileService",
    fileName=cms.string(options.outputFile)
)


# Analyzer
process.f51 = cms.EDAnalyzer(
    "F51Analyzer"
)


# Execution path
process.p = cms.Path(process.f51)


# Print processing summary
process.options = cms.untracked.PSet(
    wantSummary=cms.untracked.bool(True)
)
