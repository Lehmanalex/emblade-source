// Copyright (c) 2010 Satoshi Nakamoto
// Copyright (c) 2009-2019 The Bitcoin Core developers
// Copyright (c) 2025 The Emblade Core developers – Alexander Lehman
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <chainparams.h>
#include <chainparamsseeds.h>
#include <consensus/merkle.h>
#include <tinyformat.h>
#include <util/system.h>
#include <util/strencodings.h>
#include <versionbitsinfo.h>

#include <assert.h>
#include <boost/algorithm/string/classification.hpp>

/* ───────────────────────── helper ───────────────────────── */
static CBlock CreateGenesisBlock(const char* pszTimestamp,
                                 const CScript& genesisOutputScript,
                                 uint32_t nTime, uint32_t nNonce,
                                 uint32_t nBits, int32_t nVersion,
                                 const CAmount& genesisReward)
{
    CMutableTransaction txNew;
    txNew.nVersion = 1;
    txNew.vin.resize(1);
    txNew.vout.resize(1);
    txNew.vin[0].scriptSig =
        CScript() << 486604799 << CScriptNum(4)
                  << std::vector<unsigned char>(
                         (const unsigned char*)pszTimestamp,
                         (const unsigned char*)pszTimestamp + strlen(pszTimestamp));
    txNew.vout[0].nValue       = genesisReward;
    txNew.vout[0].scriptPubKey = genesisOutputScript;

    CBlock genesis;
    genesis.nTime          = nTime;
    genesis.nBits          = nBits;
    genesis.nNonce         = nNonce;
    genesis.nVersion       = nVersion;
    genesis.vtx.push_back(MakeTransactionRef(std::move(txNew)));
    genesis.hashPrevBlock.SetNull();
    genesis.hashMerkleRoot = BlockMerkleRoot(genesis);
    return genesis;
}

/* ───────────── shared coin-base script ───────────── */
static const char* EMBLADE_TIMESTAMP =
    "March 9th 2025, is a good day to make millions";

static const CScript EMBLADE_GENESIS_SCRIPT = CScript() << ParseHex(
    "049ab50dd4439a482317d3f30e4a0460b1f7e677b063521bc0f7f42f8618b14c"
    "169b79521badeeedc044209d62f12320ede895b94c47782dd3de6e08771d34f537")
    << OP_CHECKSIG;

/* =====================================================================
 *  Main-net
 * =================================================================== */
class CMainParams : public CChainParams {
public:
    CMainParams()
    {
        strNetworkID = CBaseChainParams::MAIN;
        /* --- consensus params unchanged from before --- */
        consensus.nSubsidyHalvingInterval         = 500000;
        consensus.BIP16Exception                  = uint256();
        consensus.BIP34Height                     = 1;
        consensus.BIP34Hash                       = uint256();
        consensus.BIP65Height                     = 1;
        consensus.BIP66Height                     = 1;
        consensus.CSVHeight                       = 1;
        consensus.SegwitHeight                    = 1;
        consensus.MinBIP9WarningHeight            = 1 + consensus.nMinerConfirmationWindow;
        consensus.powLimit                        = uint256S("00000fffffffffffffffffffffffffffffffffffffffffffffffffffffffffff");
        consensus.nPowTargetTimespan              = 1800;
        consensus.nPowTargetSpacing               = 15;
        consensus.fPowAllowMinDifficultyBlocks    = false;
        consensus.fPowNoRetargeting               = false;
        consensus.nRuleChangeActivationThreshold  = 1;
        consensus.nMinerConfirmationWindow        = 2016;

        /* ─── genesis values ─── */
        const uint32_t GEN_TIME   = 1741578992;
        const uint32_t GEN_BITS   = 0x1e0ffff0;
        const uint32_t GEN_NONCE  = 2000275733;
        const CAmount  GEN_REWARD = 1 * COIN;

        genesis = CreateGenesisBlock(
            EMBLADE_TIMESTAMP,
            EMBLADE_GENESIS_SCRIPT,
            GEN_TIME,
            GEN_NONCE,
            GEN_BITS,
            /*version*/ 1,
            GEN_REWARD);

        consensus.hashGenesisBlock = genesis.GetHash();
        assert(consensus.hashGenesisBlock ==
               uint256S("0x00000db135ff327350f373644f348dae7d2f3813369c3acaf6f858323f656246"));
        assert(genesis.hashMerkleRoot ==
               uint256S("0x3882a6e19b07de62d6f3754f6e2637cfa651a464535ebf9f45c576b211ffc997"));

        pchMessageStart[0] = 0xb1;
        pchMessageStart[1] = 0x0c;
        pchMessageStart[2] = 0x4b;
        pchMessageStart[3] = 0x1e;
        nDefaultPort       = 15151;
        nPruneAfterHeight  = 100000;

        m_assumed_blockchain_size  = 2;
        m_assumed_chain_state_size = 1;

        vSeeds.clear();
        vSeeds.emplace_back("144.126.133.21");

        base58Prefixes[PUBKEY_ADDRESS]  = std::vector<unsigned char>(1, 33);
        base58Prefixes[SCRIPT_ADDRESS]  = std::vector<unsigned char>(1, 5);
        base58Prefixes[SECRET_KEY]      = std::vector<unsigned char>(1, 128);
        base58Prefixes[EXT_PUBLIC_KEY]  = {0x04, 0x88, 0xB2, 0x1E};
        base58Prefixes[EXT_SECRET_KEY]  = {0x04, 0x88, 0xAD, 0xE4};

        bech32_hrp = "emb";

        checkpointData = { { {0, consensus.hashGenesisBlock} } };
        chainTxData    = { GEN_TIME, 1, 0 };

        fDefaultConsistencyChecks = false;
        fRequireStandard          = true;
        m_is_test_chain           = false;
        m_is_mockable_chain       = false;
    }
};

/* =====================================================================
 *  Test-net
 * =================================================================== */
class CTestNetParams : public CChainParams {
public:
    CTestNetParams()
    {
        strNetworkID = CBaseChainParams::TESTNET;
        consensus.nSubsidyHalvingInterval      = 500000;
        consensus.BIP16Exception               = uint256();
        consensus.BIP34Height                  = 1;
        consensus.BIP65Height                  = 1;
        consensus.BIP66Height                  = 1;
        consensus.CSVHeight                    = 1;
        consensus.SegwitHeight                 = 1;
        consensus.MinBIP9WarningHeight         = 1 + consensus.nMinerConfirmationWindow;
        consensus.powLimit                     = uint256S("00000fffffffffffffffffffffffffffffffffffffffffffffffffffffffffff");
        consensus.nPowTargetTimespan           = 1800;
        consensus.nPowTargetSpacing            = 15;
        consensus.fPowAllowMinDifficultyBlocks = true;
        consensus.fPowNoRetargeting            = false;
        consensus.nRuleChangeActivationThreshold = 1;
        consensus.nMinerConfirmationWindow     = 2016;

        const uint32_t GEN_TIME   = 1741578992;
        const uint32_t GEN_BITS   = 0x1e0ffff0;
        const uint32_t GEN_NONCE  = 2415886;
        const CAmount  GEN_REWARD = 1 * COIN;

        genesis = CreateGenesisBlock(
            EMBLADE_TIMESTAMP,
            EMBLADE_GENESIS_SCRIPT,
            GEN_TIME,
            GEN_NONCE,
            GEN_BITS,
            1,
            GEN_REWARD);

        consensus.hashGenesisBlock = genesis.GetHash();
        assert(consensus.hashGenesisBlock ==
               uint256S("0x00000e1280f3d7f384e297d82e12ab163f4850b4c735989d6b905908ecc88d80"));
        assert(genesis.hashMerkleRoot ==
               uint256S("0x3882a6e19b07de62d6f3754f6e2637cfa651a464535ebf9f45c576b211ffc997"));

        pchMessageStart[0] = 0xb1;
        pchMessageStart[1] = 0x0c;
        pchMessageStart[2] = 0x54;
        pchMessageStart[3] = 0x1e;
        nDefaultPort       = 25151;
        nPruneAfterHeight  = 1000;

        m_assumed_blockchain_size  = 1;
        m_assumed_chain_state_size = 1;
        vFixedSeeds.clear();
        vSeeds.clear();

        base58Prefixes[PUBKEY_ADDRESS]  = std::vector<unsigned char>(1, 111);
        base58Prefixes[SCRIPT_ADDRESS]  = std::vector<unsigned char>(1, 196);
        base58Prefixes[SECRET_KEY]      = std::vector<unsigned char>(1, 239);
        base58Prefixes[EXT_PUBLIC_KEY]  = {0x04, 0x35, 0x87, 0xCF};
        base58Prefixes[EXT_SECRET_KEY]  = {0x04, 0x35, 0x83, 0x94};

        bech32_hrp = "temb";

        checkpointData = { { {0, consensus.hashGenesisBlock} } };
        chainTxData    = { GEN_TIME, 1, 0 };

        fDefaultConsistencyChecks = false;
        fRequireStandard          = false;
        m_is_test_chain           = true;
        m_is_mockable_chain       = false;
    }
};

/* =====================================================================
 *  Reg-test
 * =================================================================== */
class CRegTestParams : public CChainParams {
public:
    CRegTestParams()
    {
        strNetworkID = CBaseChainParams::REGTEST;
        consensus.nSubsidyHalvingInterval      = 150;
        consensus.BIP16Exception               = uint256();
        consensus.BIP34Height                  = 1;
        consensus.BIP65Height                  = 1;
        consensus.BIP66Height                  = 1;
        consensus.CSVHeight                    = 1;
        consensus.SegwitHeight                 = 1;
        consensus.MinBIP9WarningHeight         = 1 + consensus.nMinerConfirmationWindow;
        consensus.powLimit                     = uint256S("7fffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff");
        consensus.nPowTargetTimespan           = 1800;
        consensus.nPowTargetSpacing            = 15;
        consensus.fPowAllowMinDifficultyBlocks = true;
        consensus.fPowNoRetargeting            = true;
        consensus.nRuleChangeActivationThreshold = 1;
        consensus.nMinerConfirmationWindow     = 144;

        const uint32_t GEN_TIME   = 1741578992;
        const uint32_t GEN_BITS   = 0x207fffff;
        const uint32_t GEN_NONCE  = 0;
        const CAmount  GEN_REWARD = 1 * COIN;

        genesis = CreateGenesisBlock(
            EMBLADE_TIMESTAMP,
            EMBLADE_GENESIS_SCRIPT,
            GEN_TIME,
            GEN_NONCE,
            GEN_BITS,
            1,
            GEN_REWARD);

        consensus.hashGenesisBlock = genesis.GetHash();
        assert(consensus.hashGenesisBlock ==
               uint256S("0x538ae72752a07f16e8d68ec1494cb02c059cc8ed865359805a855986d41704e4"));
        assert(genesis.hashMerkleRoot ==
               uint256S("0x3882a6e19b07de62d6f3754f6e2637cfa651a464535ebf9f45c576b211ffc997"));

        pchMessageStart[0] = 0xca;
        pchMessageStart[1] = 0xfe;
        pchMessageStart[2] = 0xba;
        pchMessageStart[3] = 0xbe;
        nDefaultPort       = 18444;
        nPruneAfterHeight  = 1000;

        m_assumed_blockchain_size  = 0;
        m_assumed_chain_state_size = 0;
        vFixedSeeds.clear();
        vSeeds.clear();

        base58Prefixes[PUBKEY_ADDRESS]  = std::vector<unsigned char>(1, 111);
        base58Prefixes[SCRIPT_ADDRESS]  = std::vector<unsigned char>(1, 196);
        base58Prefixes[SECRET_KEY]      = std::vector<unsigned char>(1, 239);
        base58Prefixes[EXT_PUBLIC_KEY]  = {0x04, 0x35, 0x87, 0xCF};
        base58Prefixes[EXT_SECRET_KEY]  = {0x04, 0x35, 0x83, 0x94};

        bech32_hrp = "remb";

        checkpointData = { { {0, consensus.hashGenesisBlock} } };
        chainTxData    = { GEN_TIME, 1, 0 };

        fDefaultConsistencyChecks = true;
        fRequireStandard          = true;
        m_is_test_chain           = true;
        m_is_mockable_chain       = true;
    }
};

/* ===================================================================== */
static std::unique_ptr<const CChainParams> globalChainParams;

const CChainParams& Params()
{
    assert(globalChainParams);
    return *globalChainParams;
}

std::unique_ptr<const CChainParams> CreateChainParams(const std::string& chain)
{
    if (chain == CBaseChainParams::MAIN)    return std::unique_ptr<const CChainParams>(new CMainParams());
    if (chain == CBaseChainParams::TESTNET) return std::unique_ptr<const CChainParams>(new CTestNetParams());
    if (chain == CBaseChainParams::REGTEST) return std::unique_ptr<const CChainParams>(new CRegTestParams());
    throw std::runtime_error(strprintf("%s: Unknown chain %s.", __func__, chain));
}

void SelectParams(const std::string& network)
{
    SelectBaseParams(network);
    globalChainParams = CreateChainParams(network);
}
