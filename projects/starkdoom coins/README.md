# StarkCoin & DoomCoin: ERC-20 Tokens on Sepolia

<table><tr>
<td align="center" width="50%"><img src="images/image1.png" width="100%" alt="StarkCoin (STKC) — gold and red visual identity"><br><sub>StarkCoin (STKC) — gold and red visual identity</sub></td>
<td align="center" width="50%"><img src="images/image2.png" width="100%" alt="DoomCoin (DOOM) — green and silver visual identity"><br><sub>DoomCoin (DOOM) — green and silver visual identity</sub></td>
</tr></table>

**Laboratory report** \| Ethereum Sepolia Testnet \| December 2026

## Project overview

This project demonstrates the creation of two educational meme tokens
using MetaMask, OpenZeppelin Contracts Wizard, Remix IDE and Sepolia
Etherscan. StarkCoin was developed as the main laboratory token;
DoomCoin was added to demonstrate a manual exchange between two ERC-20
tokens.

| **Token**        | **Initial supply** | **Verified final holders** |
|------------------|--------------------|----------------------------|
| StarkCoin (STKC) | 1,000,000          | 2                          |
| DoomCoin (DOOM)  | 750,000            | 2                          |

Scope: all transactions used testnet assets. The exchange was performed
between two accounts controlled by the same student; an independent
student-to-student transfer has not yet been documented.

# 1. Stage 1 — Design your meme coin

Both tokens use Marvel-inspired visual concepts for a classroom
exercise. StarkCoin represents innovation and futuristic engineering,
while DoomCoin represents scientific intelligence and technological
power. The artwork is fan-inspired, not an official Marvel product.

| **Parameter**      | **StarkCoin**    | **DoomCoin**               |
|--------------------|------------------|----------------------------|
| Ticker             | STKC             | DOOM                       |
| Initial supply     | 1,000,000        | 750,000                    |
| Decimals           | 18               | 18 (project configuration) |
| Standard / network | ERC-20 / Sepolia | ERC-20 / Sepolia           |
| Initial recipient  | Account 1        | Account 2                  |

## Purpose of the tokens

The purpose is to learn wallet operation, smart contract deployment,
ERC-20 token distribution, gas fees, blockchain transaction records and
block explorer verification. Neither token is intended for investment or
real-world payment.

## Planned tokenomics

The instructor’s example allocation is used as a proposed educational
distribution. These allocations were not executed on-chain.

| **Recipient**                   | **Allocation** | **STKC**  | **DOOM** |
|---------------------------------|----------------|-----------|----------|
| Students (40 in example)        | 50%            | 500,000   | 375,000  |
| University Blockchain Club      | 20%            | 200,000   | 150,000  |
| Academic activities and rewards | 20%            | 200,000   | 150,000  |
| Future student projects         | 10%            | 100,000   | 75,000   |
| Total                           | 100%           | 1,000,000 | 750,000  |

If the student allocation were shared equally among 40 students, each
would receive 12,500 STKC and 9,375 DOOM. Actual balances are reported
separately in Stage 3.

# 2. Stage 2 — Create and deploy the token

## Step 1. Create educational wallets

MetaMask was installed and connected to Ethereum Sepolia. Two Ethereum
accounts were used for the experiment. Their public addresses identify
recipients, while private keys and recovery phrases must remain
confidential.

## Step 2. Obtain test ETH

The Alchemy faucet rejected the request because it required at least
0.001 ETH on Ethereum Mainnet. To avoid spending real funds, the Sepolia
PoW Faucet was used instead. The claim of 0.105 SepETH was confirmed.
Later screenshots show a higher available balance; the report does not
infer the source of the additional test ETH.

<table><tr>
<td align="center" width="50%"><img src="images/image3.png" width="100%" alt="Figure 1. Sepolia settings (chain ID 11155111)."><br><sub>Figure 1. Sepolia settings (chain ID 11155111).</sub></td>
<td align="center" width="50%"><img src="images/image4.png" width="100%" alt="Figure 2. Alchemy faucet balance requirement."><br><sub>Figure 2. Alchemy faucet balance requirement.</sub></td>
</tr></table>

<table><tr>
<td align="center" width="50%"><img src="images/image5.png" width="100%" alt="Figure 3. Successful 0.105 SepETH faucet claim."><br><sub>Figure 3. Successful 0.105 SepETH faucet claim.</sub></td>
<td align="center" width="50%"><img src="images/image6.png" width="100%" alt="Figure 4. Account 2 funded with 0.100 SepoliaETH for gas."><br><sub>Figure 4. Account 2 funded with 0.100 SepoliaETH for gas.</sub></td>
</tr></table>

# 2.1 Smart contract generation and compilation

## Step 3. Generate the ERC-20 contract

OpenZeppelin Contracts Wizard generated the StarkCoin contract with name
StarkCoin, symbol STKC, 18 decimals and a premint of 1,000,000 tokens.
No unnecessary advanced features were selected. The constructor accepts
a recipient address and assigns the initial supply to it.

<table><tr>
<td align="center" width="50%"><img src="images/image7.png" width="100%" alt="Figure 5. StarkCoin parameters in the Wizard."><br><sub>Figure 5. StarkCoin parameters in the Wizard.</sub></td>
<td align="center" width="50%"><img src="images/image8.png" width="100%" alt="Figure 6. Successful compilation with Solidity 0.8.34."><br><sub>Figure 6. Successful compilation with Solidity 0.8.34.</sub></td>
</tr></table>

## StarkCoin Solidity contract

```solidity
// SPDX-License-Identifier: MIT
// Compatible with OpenZeppelin Contracts ^5.7.0
pragma solidity ^0.8.27;

import {ERC20} from "@openzeppelin/contracts/token/ERC20/ERC20.sol";

contract StarkCoin is ERC20 {
    constructor(address recipient) ERC20("StarkCoin", "STKC") {
        _mint(recipient, 1000000 * 10 ** decimals());
    }
}
```

Source file: [contracts/StarkCoin.sol](contracts/StarkCoin.sol)

The generated source references OpenZeppelin Contracts 5.7.0. The
compiler version shown in Remix is 0.8.34, compatible with the pragma.
The standard ERC-20 implementation supplies balance and transfer
functionality; no additional public mint function is present in the
displayed contract.

## DoomCoin configuration

The second token was created using the same ERC-20 workflow. Its initial
mint of 750,000 DOOM to Account 2 is confirmed by Etherscan. The
complete DoomCoin source is not visible in the submitted evidence, so it
is not reproduced as an exact source listing.

# 2.2 StarkCoin deployment and verification

## Step 4. Compile and deploy

Remix was connected to MetaMask through the Browser Extension
environment. The network was set to Sepolia, the recipient was Account
1, and the transaction value was zero. Deployment completed and Remix
displayed a successful Routescan verification message.

<img src="images/image9.png" width="800" alt="Screenshot">

Figure 7. StarkCoin deployed on Sepolia; Remix shows one deployed
contract.

## Step 5. Verify deployment

The contract was located on Sepolia Etherscan, which identified
StarkCoin (STKC) through its token tracker. The token was imported into
MetaMask and the initial balance of 1,000,000 STKC was displayed.

<table><tr>
<td align="center" width="50%"><img src="images/image10.png" width="100%" alt="Figure 8. StarkCoin contract and token tracker."><br><sub>Figure 8. StarkCoin contract and token tracker.</sub></td>
<td align="center" width="50%"><img src="images/image11.png" width="100%" alt="Figure 9. Initial STKC wallet balance."><br><sub>Figure 9. Initial STKC wallet balance.</sub></td>
</tr></table>

Contract address: 0xeA9e441BCCbE0E20f9F1BD17f4295b89B9c16d8A

Explorer:
https://sepolia.etherscan.io/token/0xeA9e441BCCbE0E20f9F1BD17f4295b89B9c16d8A

# 2.3 DoomCoin deployment and verification

DoomCoin was deployed on Sepolia through Account 1, which signed the
contract creation transaction and paid the gas fee. The constructor
recipient was Account 2. The deployer and the initial token recipient
can be different Ethereum addresses.

<table><tr>
<td align="center" width="50%"><img src="images/image12.png" width="100%" alt="Figure 10. Deployment confirmation on Sepolia, signed by Account 1."><br><sub>Figure 10. Deployment confirmation on Sepolia, signed by Account 1.</sub></td>
<td align="center" width="50%"><img src="images/image13.png" width="100%" alt="Figure 11. Successful constructor transaction in Remix."><br><sub>Figure 11. Successful constructor transaction in Remix.</sub></td>
</tr></table>

The estimated deployment fee in the confirmation screen was 0.0093
SepoliaETH. Remix displayed the contract address as 0x76e…b8f3C and
deployment transaction hash as 0x8c0…52b34. Full values are not legible
in the provided screenshot.

<img src="images/image14.png" width="350" alt="Screenshot">

Figure 12. Account 2 holds 750,000 DOOM, 3,000 STKC and 0.100
SepoliaETH.

# 3. Stage 3 — Token transfers

## Initial StarkCoin transfer

Account 1 transferred 3,000 STKC to Account 2. After importing the token
into the receiving account, the balances were 997,000 STKC and 3,000
STKC respectively. Sepolia Etherscan showed the initial mint and the
subsequent transfer as separate records.

<table><tr>
<td align="center" width="50%"><img src="images/image15.png" width="100%" alt="Figure 13. Account 2 receives 3,000 STKC."><br><sub>Figure 13. Account 2 receives 3,000 STKC.</sub></td>
<td align="center" width="50%"><img src="images/image16.png" width="100%" alt="Figure 14. Etherscan records the mint and transfer."><br><sub>Figure 14. Etherscan records the mint and transfer.</sub></td>
</tr></table>

## Additional exercise: manual token exchange

Two separate ERC-20 transfers were performed: Account 1 sent 120 STKC to
Account 2, and Account 2 sent 1,000 DOOM to Account 1. The illustrative
exchange ratio is 1 STKC ≈ 8.333 DOOM. It is not a market price or an
automated atomic swap.

<table><tr>
<td align="center" width="50%"><img src="images/image17.png" width="100%" alt="Figure 15. STKC transfer confirmation; estimated fee 0.0001 SepoliaETH."><br><sub>Figure 15. STKC transfer confirmation; estimated fee 0.0001 SepoliaETH.</sub></td>
<td align="center" width="50%"><img src="images/image18.png" width="100%" alt="Figure 16. DOOM transfer confirmation; estimated fee 0.0002 SepoliaETH."><br><sub>Figure 16. DOOM transfer confirmation; estimated fee 0.0002 SepoliaETH.</sub></td>
</tr></table>

The combined estimated network fee was 0.0003 SepoliaETH. Fees were paid
in test ETH, not in either meme token.

# 3.1 Final balances and blockchain evidence

| **Token** | **Account 1** | **Account 2** | **Total** |
|-----------|---------------|---------------|-----------|
| STKC      | 996,880       | 3,120         | 1,000,000 |
| DOOM      | 1,000         | 749,000       | 750,000   |

<table><tr>
<td align="center" width="50%"><img src="images/image19.png" width="100%" alt="Figure 17. Account 1 final wallet balances."><br><sub>Figure 17. Account 1 final wallet balances.</sub></td>
<td align="center" width="50%"><img src="images/image20.png" width="100%" alt="Figure 18. Account 2 final wallet balances."><br><sub>Figure 18. Account 2 final wallet balances.</sub></td>
</tr></table>

## Final Etherscan verification

StarkCoin has two holders and three token transfer records (including
minting); DoomCoin has two holders and two token transfer records
(including minting).

<table><tr>
<td align="center" width="50%"><img src="images/image21.png" width="100%" alt="Figure 19. STKC transfer history."><br><sub>Figure 19. STKC transfer history.</sub></td>
<td align="center" width="50%"><img src="images/image22.png" width="100%" alt="Figure 20. STKC holder distribution."><br><sub>Figure 20. STKC holder distribution.</sub></td>
</tr></table>

<table><tr>
<td align="center" width="50%"><img src="images/image23.png" width="100%" alt="Figure 21. DOOM transfer history."><br><sub>Figure 21. DOOM transfer history.</sub></td>
<td align="center" width="50%"><img src="images/image24.png" width="100%" alt="Figure 22. DOOM holder distribution."><br><sub>Figure 22. DOOM holder distribution.</sub></td>
</tr></table>

# 4. Results, limitations and conclusion

## Actual token distribution

| **Token** | **Account 1** | **Account 2** |
|-----------|---------------|---------------|
| STKC      | 99.688%       | 0.312%        |
| DOOM      | 0.1333%       | 99.8667%      |

The observed distribution reflects the recorded test transfers, not the
planned student and club allocation. The initial mint records and final
balances reconcile for both tokens.

## Learning outcomes

The experiment demonstrated how public wallet addresses are used to
receive ERC-20 tokens, how smart contracts define the initial supply,
how test ETH pays for transaction execution, and how transaction hashes
and token holders are tracked using a block explorer. It also
illustrated the distinction between contract creator and token
recipient.

## Limitations

The instructor’s Stage 3 describes a transfer from one student to
another and then to a third student. The documented activity instead
used two accounts controlled by one student. This verifies transfer
functionality but does not establish that a transfer between separate
students or the full three-person sequence occurred. The manual exchange
is an additional exercise and is not an automated exchange. The planned
tokenomics allocations remain unexecuted. The full DoomCoin contract
address, exact source and deployment hash were not captured in the
visible evidence.

## Conclusion

StarkCoin and DoomCoin were successfully created and deployed as
educational ERC-20 tokens on Ethereum Sepolia. The initial supplies,
subsequent transfers and final balances were verified through MetaMask
and Sepolia Etherscan. The project demonstrated the practical blockchain
workflow from token design to contract deployment and token transfer,
and showed how two separate transactions can be used to simulate a token
exchange without real financial assets.

## References and tools

1\. Group 625.25ES coin establishment(1).pdf — instructor laboratory
instructions, pp. 1–4.

2\. MetaMask — https://metamask.io/

3\. OpenZeppelin Contracts Wizard — https://wizard.openzeppelin.com/

4\. Remix IDE — https://app.remix.live/

5\. Sepolia PoW Faucet — https://sepolia-faucet.pk910.de/

6\. Alchemy Sepolia Faucet —
https://www.alchemy.com/faucets/ethereum-sepolia

7\. Sepolia Etherscan — https://sepolia.etherscan.io/

Evidence: original screenshots supplied during the laboratory; token
artwork generated for the educational project.

Full report: [Word document](report/StarkCoin_DoomCoin_Lab_Report.docx)
