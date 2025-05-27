import FWCore.ParameterSet.Config as cms

process = cms.Process("F51")

# Message logging
process.load("FWCore.MessageService.MessageLogger_cfi")
process.MessageLogger.cerr.FwkReport.reportEvery = 100

# Geometry, Conditions, Magnetic Field (UL18 Data)
process.load("Configuration.StandardSequences.GeometryRecoDB_cff")
process.load("Configuration.StandardSequences.MagneticField_cff")
process.load("Configuration.StandardSequences.FrontierConditions_GlobalTag_cff")

from Configuration.AlCa.autoCond import autoCond
process.GlobalTag.globaltag = autoCond['run2_data']

# Limit events for testing
#process.maxEvents = cms.untracked.PSet(input=cms.untracked.int32(2000))
process.maxEvents = cms.untracked.PSet(input=cms.untracked.int32(-1))

# Run locally
#process.source = cms.Source("PoolSource",
#    fileNames=cms.untracked.vstring(
#        'root://cms-xrd-global.cern.ch////store/data/Run2018C/EGamma/AOD/15Feb2022_UL2018-v1/2830000/F3AE2357-6A7B-F64A-9B49-72890A99A975.root'
#    )
#)

# Input source (CRAB)
process.source = cms.Source("PoolSource",
    fileNames=cms.untracked.vstring()
)

# Output ROOT file
process.TFileService = cms.Service("TFileService",
    fileName = cms.string("f51_data_aod.root")
)

# Run the analyzer
process.f51 = cms.EDAnalyzer("F51Analyzer")

# Path
process.p = cms.Path(process.f51)
