**Purpose:** فهرس دخول لمجلد 02_Architecture.

**Description:** يغطي هذا المجلد المعمارية من زوايا متعددة: بنيوية (Block/Component/Deployment)، سلوكية (DataFlow/Sequence)، وقرارات (ADR/DesignPrinciples).

**Technical Details:**
| الملف | يغطي |
|---|---|
| SystemArchitecture.md | الطبقات الأربع (Edge/Gateway/Cloud/Application) |
| BlockDiagram.md | سلسلة الإشارة التناظرية الفعلية |
| DataFlow.md | مسار البيانات من الحساس للداشبورد |
| SequenceDiagram.md | تسلسل زمني لعملية معايرة/قراءة |
| ComponentDiagram.md | وحدات الفيرموير البرمجية |
| DeploymentDiagram.md | النشر الفيزيائي الحالي والمخطَّط |
| ArchitectureDecisionRecords.md | فهرس قرارات ADR |
| DesignPrinciples.md | المبادئ اللي حكمت كل قرار |
| TechnologyStack.md | التقنيات الفعلية المستخدمة |
| CommunicationProtocols.md | SPI/Analog/HTTP/مستقبلاً MQTT |
| SecurityArchitecture.md | الحالي مقابل المخطَّط |
| Scalability.md | حدود التوسع المعروفة |
| Limitations.md | القيود التقنية الحالية بصراحة |
| ArchitectureStatus.md | حالة حيّة |

**Dependencies:** `docs/adr-001-cloud-infrastructure.md`, `docs/hardware-engineering-review.md`, `docs/bom-verified.md`.

**Limitations:** لا شيء إضافي على مستوى الفهرس.

**Notes:** هذا المجلد يوثّق قرارات معمارية متّخذة فعلاً — لا يقترح معمارية جديدة.

**Status:** Complete for Phase 0 scope.

**Version:** 1.0

**Last Update:** بعد اعتماد 01_Project_Overview.

**References:** جذر المستودع.
